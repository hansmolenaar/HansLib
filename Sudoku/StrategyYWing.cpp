#include "StrategyYWing.h"

#include "BivalueFields.h"
#include "FieldsInfo.h"
#include "Logging.h"
#include "OrderedValuePair.h"
#include "SudokuUtils.h"
#include "Visibility.h"
#include <optional>

using namespace Sudoku;

namespace
{
std::string GetName()
{
   return "Y-wing";
}

struct YWing
{
   Value valueToEliminate;
   Field hinge;
   Field wing1;
   Field wing2;
   FieldBits commonActiveFields;
};

bool IsYWing(const FieldsInfo &finfo, YWing &ywing)
{
   const auto visible1 = finfo.getTopology().getVisibleFields(ywing.wing1);
   const auto visible2 = finfo.getTopology().getVisibleFields(ywing.wing2);
   ywing.commonActiveFields = visible1 & visible2 & finfo.getActiveFields();
   ywing.commonActiveFields.reset(ywing.hinge);
   return ywing.commonActiveFields.any();
}

} // namespace

std::string StrategyYWing::getName() const
{
   return GetName();
}

void StrategyYWing::collect(const FieldsInfo &finfo, FieldValues &result)
{
   const auto &grid = finfo.getGrid();
   const BivalueFields &bvf = finfo.getBivalueFields();
   for (Field hinge : SudokuUtils::FieldBitsToRange(bvf.getAllBivalueFields()))
   {
      const auto ovp = grid[hinge].isOrderedValuePair();
      const Value vmin = ovp.value().valueMin;
      const Value vmax = ovp.value().valueMax;
      for (Value value : ValueAll)
      {
         if (value == vmin || value == vmax)
         {
            continue;
         }
         const auto &valueMinFields =
             bvf.getFieldBitsContainingValues(vmin, value) & finfo.getTopology().getVisibleFields(hinge);
         const auto &valueMaxFields =
             bvf.getFieldBitsContainingValues(vmax, value) & finfo.getTopology().getVisibleFields(hinge);
         if (valueMinFields.none() || valueMaxFields.none())
         {
            continue;
         }
         for (Field fmin : SudokuUtils::FieldBitsToRange(valueMinFields))
         {
            for (Field fmax : SudokuUtils::FieldBitsToRange(valueMaxFields))
            {
               if (Visibility::areVisible(fmin, fmax))
               {
                  continue;
               }

               YWing ywing{value, hinge, fmin, fmax};
               if (IsYWing(finfo, ywing))
               {
                  for (Field f : SudokuUtils::FieldBitsToRange(ywing.commonActiveFields))
                  {
                     Utilities::MyAssert(!grid[f].isSolved());
                  }
                  const auto prvSize = result.size();
                  result.add(ywing.commonActiveFields, ywing.valueToEliminate);
                  const auto change = result.size() - prvSize;
                  if (Logging::getDoLog() && change > 0)
                  {
                     Logging logMessage;
                     logMessage.strategyName = GetName();
                     logMessage.numChanges = change;
                     logMessage.info << "Y-wing with value " << ywing.valueToEliminate;
                     logMessage.info << " with hinge cell " << Cell::get(ywing.hinge);
                     logMessage.info << " and wing cells " << Cell::get(ywing.wing1) << " and "
                                     << Cell::get(ywing.wing2);
                     std::cout << logMessage;
                  }
               }
            }
         }
      }
   }
}
