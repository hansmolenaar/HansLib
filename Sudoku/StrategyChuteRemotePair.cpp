#include "StrategyChuteRemotePair.h"

#include "Chute.h"
#include "Combinations.h"
#include "FieldsInfo.h"
#include "Logging.h"
#include "SudokuDefines.h"
#include "SudokuUtils.h"
#include "Visibility.h"
#include <optional>

using namespace Sudoku;
using namespace Utilities;

namespace
{
std::string GetName()
{
   return "Chute Remote Pair";
}

struct ChuteRemotePair
{
   OrderedValuePair orderedValuePair;
   Field field1;
   House lineHosue1;
   Field field2;
   House lineHosue2;
   Value valueToEliminate;
   FieldBits fieldsToEliminateFrom;
};

std::optional<ChuteRemotePair> isChuteRemotePair(const FieldsInfo &finfo, const std::vector<Field> &fields2,
                                                 ChuteType chuteType, const OrderedValuePair &ovp)
{
   MyAssert(fields2.size() == 2);
   ChuteRemotePair crp{ovp};
   crp.field1 = fields2[0];
   crp.field2 = fields2[1];
   if (Visibility::areVisible(crp.field1, crp.field2))
   {
      return {};
   }

   crp.lineHosue1 = Chute::toLineHouse(chuteType, crp.field1);
   crp.lineHosue2 = Chute::toLineHouse(chuteType, crp.field2);

   // Get the 3 inivible fields
   const GridTopology &topoloogy = finfo.getTopology();
   const FieldBits chuteFields = topoloogy.getChuteFields(chuteType);
   FieldBits invisibleFields =
       chuteFields & ~topoloogy.getVisibleFields(crp.field1) & ~topoloogy.getVisibleFields(crp.field2);
   invisibleFields.reset(crp.field1);
   invisibleFields.reset(crp.field2);
   MyAssert(invisibleFields.count() == 3);
   const bool containsVmin = (invisibleFields & finfo.getFieldsWithValue(ovp.valueMin)).any();
   const bool containsVmax = (invisibleFields & finfo.getFieldsWithValue(ovp.valueMax)).any();
   if (containsVmin != containsVmax)
   {
      crp.valueToEliminate = (containsVmin ? ovp.valueMin : ovp.valueMax);
      crp.fieldsToEliminateFrom = finfo.getActiveFields() & chuteFields & topoloogy.getVisibleFields(crp.field1) &
                                  topoloogy.getVisibleFields(crp.field2);
      crp.fieldsToEliminateFrom.reset(crp.field1);
      crp.fieldsToEliminateFrom.reset(crp.field2);
      return crp;
   }
   return {};
}

void CollectCandidates(const FieldsInfo &finfo, const ChuteRemotePair &crp, FieldValues &fieldValues)
{
   const auto prvSize = fieldValues.size();
   fieldValues.add(crp.fieldsToEliminateFrom, crp.valueToEliminate);
   const auto change = fieldValues.size() - prvSize;
   if (Logging::getDoLog() && change > 0)
   {
      Logging logMessage;
      logMessage.numChanges = change;
      logMessage.strategyName = GetName();
      logMessage.info << "Chute remote pair with  cell " << Cell::get(crp.field1) << " in house " << crp.lineHosue1;
      logMessage.info << "and  cell " << Cell::get(crp.field2) << " in house " << crp.lineHosue2;
      logMessage.info << " eliminates value " << crp.valueToEliminate;
      std::cout << logMessage;
   }
}

}; // namespace

void StrategyChuteRemotePair::collect(const FieldsInfo &finfo, FieldValues &fieldValues)
{
   // Loop over chute
   //    any pair of bivalue cells in chute?
   //    Are they on different line-houses?
   //    Determine 'middle' cells -> cells in the chute that are not visible to the bivalue cells
   //    Do they contains exactly one of the bivalues?
   //    Remove that value from all cells visible to the bivalue cells in the chute

   const auto &bivalueFields = finfo.getBivalueFields();
   for (auto chute : ChuteAll)
   {
      const FieldBits chuteFields = finfo.getTopology().getChuteFields(chute);
      if ((bivalueFields.getAllBivalueFields() & chuteFields).none())
      {
         // Quick exit
         continue;
      }
      for (auto ovp : bivalueFields.get())
      {
         const auto bvf = bivalueFields.getFieldBitsContaining(ovp);
         const auto bivalueFieldsInChute = chuteFields & bvf;
         const auto bivalueCount = bivalueFieldsInChute.count();
         if (bivalueCount < 2)
         {
            continue;
         }
         const std::vector<Field> fields = SudokuUtils::FieldBitsToVector(bivalueFieldsInChute);
         Combinations<Value> combinations(fields, 2);
         do
         {
            const auto crp = isChuteRemotePair(finfo, fields, chute, ovp);
            if (crp.has_value())
            {
               CollectCandidates(finfo, crp.value(), fieldValues);
            }
         } while (combinations.next());
      }
   }
}

std::string StrategyChuteRemotePair::getName() const
{
   return GetName();
}
