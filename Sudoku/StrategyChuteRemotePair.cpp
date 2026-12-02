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

struct ChuteDoubleElimination
{
   OrderedValuePair orderedValuePair;
   Field field1;
   House lineHosue1;
   Field field2;
   House lineHosue2;
   FieldBits fieldsToEliminateFrom;
};

FieldBits getInvisibleFieldsInChute(const GridTopology &topology, ChuteType chute, Field field1, Field field2)
{
   const FieldBits chuteFields = topology.getChuteFields(chute);
   FieldBits invisibleFields = chuteFields & ~topology.getVisibleFields(field1) & ~topology.getVisibleFields(field2);
   invisibleFields.reset(field1);
   invisibleFields.reset(field2);
   MyAssert(invisibleFields.count() == 3, "Expect 3 visible fields");
   return invisibleFields;
}

FieldBits getFieldsToEliminatrFrom(const FieldsInfo &finfo, ChuteType chute, Field field1, Field field2)

{
   const GridTopology &topology = finfo.getTopology();
   const FieldBits chuteFields = topology.getChuteFields(chute);
   FieldBits result =
       finfo.getActiveFields() & chuteFields & topology.getVisibleFields(field1) & topology.getVisibleFields(field2);
   result.reset(field1);
   result.reset(field2);
   return result;
}

std::optional<ChuteRemotePair> isChuteRemotePair(const FieldsInfo &finfo, const std::vector<Field> &fields2,
                                                 ChuteType chuteType, const OrderedValuePair &ovp)
{
   MyAssert(fields2.size() == 2, "isChuteRemotePair expect 2 fields, actual: " + std::to_string(fields2.size()));
   ChuteRemotePair crp{ovp};
   crp.field1 = fields2[0];
   crp.field2 = fields2[1];
   crp.lineHosue1 = Chute::toLineHouse(chuteType, crp.field1);
   crp.lineHosue2 = Chute::toLineHouse(chuteType, crp.field2);

   // Get the 3 inivible fields
   const GridTopology &topology = finfo.getTopology();
   const FieldBits invisibleFields = getInvisibleFieldsInChute(topology, chuteType, crp.field1, crp.field2);
   const bool containsVmin = (invisibleFields & finfo.getFieldsWithValue(ovp.valueMin)).any();
   const bool containsVmax = (invisibleFields & finfo.getFieldsWithValue(ovp.valueMax)).any();
   if (containsVmin != containsVmax)
   {
      crp.valueToEliminate = (containsVmin ? ovp.valueMin : ovp.valueMax);
      crp.fieldsToEliminateFrom = getFieldsToEliminatrFrom(finfo, chuteType, crp.field1, crp.field2);
      return crp;
   }
   return {};
}

std::optional<ChuteDoubleElimination> isChuteDoubleElimination(const FieldsInfo &finfo,
                                                               const std::vector<Field> &fields2, ChuteType chuteType,
                                                               const OrderedValuePair &ovp)
{
   MyAssert(fields2.size() == 2);
   ChuteDoubleElimination cde{ovp};
   cde.field1 = fields2[0];
   cde.field2 = fields2[1];
   cde.lineHosue1 = Chute::toLineHouse(chuteType, cde.field1);
   cde.lineHosue2 = Chute::toLineHouse(chuteType, cde.field2);

   // Get the 3 inivible fields
   const GridTopology &topology = finfo.getTopology();
   const FieldBits invisibleFields = getInvisibleFieldsInChute(topology, chuteType, cde.field1, cde.field2);
   // All 3 solved?
   if ((invisibleFields & finfo.getSolvedFields()).count() < 3)
   {
      return {};
   }
   const bool containsVmin = (invisibleFields & finfo.getFieldsWithValue(ovp.valueMin)).any();
   const bool containsVmax = (invisibleFields & finfo.getFieldsWithValue(ovp.valueMax)).any();
   if (!containsVmin && !containsVmax)
   {
      cde.fieldsToEliminateFrom = getFieldsToEliminatrFrom(finfo, chuteType, cde.field1, cde.field2);
      return cde;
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

void CollectCandidatesDoubleElimination(const FieldsInfo &finfo, const ChuteDoubleElimination &cde,
                                        FieldValues &fieldValues)
{
   const auto prvSize = fieldValues.size();
   fieldValues.add(cde.fieldsToEliminateFrom, cde.orderedValuePair.valueMin);
   fieldValues.add(cde.fieldsToEliminateFrom, cde.orderedValuePair.valueMax);
   const auto change = fieldValues.size() - prvSize;
   if (Logging::getDoLog() && change > 0)
   {
      Logging logMessage;
      logMessage.numChanges = change;
      logMessage.strategyName = GetName();
      logMessage.info << "Chute remote pair (double eliminations) with  cell " << Cell::get(cde.field1) << " in house "
                      << cde.lineHosue1;
      logMessage.info << "and  cell " << Cell::get(cde.field2) << " in house " << cde.lineHosue2;
      logMessage.info << " eliminates values " << cde.orderedValuePair;
      std::cout << logMessage;
   }
}

}; // namespace

void StrategyChuteRemotePair::collect(const FieldsInfo &finfo, FieldValues &fieldValues)
{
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
            if (Visibility::areVisible(combinations().at(0), combinations().at(1)))
            {
               continue;
            }
            const auto crp = isChuteRemotePair(finfo, combinations(), chute, ovp);
            if (crp.has_value())
            {
               CollectCandidates(finfo, crp.value(), fieldValues);
            }
            const auto cde = isChuteDoubleElimination(finfo, combinations(), chute, ovp);
            if (cde.has_value())
            {
               CollectCandidatesDoubleElimination(finfo, cde.value(), fieldValues);
            }

         } while (combinations.next());
      }
   }
}

std::string StrategyChuteRemotePair::getName() const
{
   return GetName();
}
