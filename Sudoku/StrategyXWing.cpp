#include "StrategyXWing.h"
#include "BilocationFields.h"
#include "CandidatesGrid.h"
#include "Combinations.h"
#include "FieldsInfo.h"
#include "Logging.h"
#include "MyAssert.h"
#include "SudokuDefines.h"
#include "Visibility.h"
#include <optional>

using namespace Sudoku;
using namespace Utilities;

namespace
{
std::string GetName()
{
   return "X-wing";
}

void collectCandidates(const FieldsInfo &finfo, Value value, const XWing &xWing, FieldValues &fieldValues)
{
   FieldBits fixedFields;
   fixedFields.set(xWing.lockedPair0.fieldMin);
   fixedFields.set(xWing.lockedPair0.fieldMax);
   fixedFields.set(xWing.lockedPair1.fieldMin);
   fixedFields.set(xWing.lockedPair1.fieldMax);
   const auto activeFields =
       finfo.getTopology().getHouseFields(xWing.house0) & ~fixedFields & finfo.getActiveFieldsWithValue(value);
   const auto prvSize = fieldValues.size();
   fieldValues.add(activeFields, value);
   const auto change = fieldValues.size() - prvSize;
   if (Logging::getDoLog() && change > 0)
   {
      Logging logMessage;
      logMessage.strategyName = GetName();
      logMessage.numChanges = change;
      logMessage.info << "LockedPair with value " << value;
      logMessage.info << " between " << xWing.lockedPair0 << " in " << xWing.house0;
      logMessage.info << " and " << xWing.lockedPair1 << " in " << xWing.house1;
      std::cout << logMessage;
   }
}

bool IsSimpleLineLockedPair(const OrderedFieldPair &lp)
{
   const auto visibility = Visibility::areVisibleVia(Cell::get(lp.fieldMin), Cell::get(lp.fieldMax));
   if (visibility.size() != 1)
   {
      return false;
   }
   return visibility.at(0) != HouseType::Box;
}

std::optional<House> getWeakConnectionVisibility(Field cell0, Field cell1)
{
   if (cell0 == cell1)
   {
      return {};
   }
   const auto visibility = Visibility::areVisibleVia(Cell::get(cell0), Cell::get(cell1));
   if (visibility.size() == 1)
   {
      const auto type = visibility.front();
      if (type != HouseType::Box)
      {
         return {House::getFromCellaAndType(Cell::get(cell0), type)};
      }
   }
   return {};
}

}; // namespace

std::optional<XWing> StrategyXWing::isXWing(Value value, std::span<const OrderedFieldPair> candidatePair)
{
   MyAssert(candidatePair.size() == 2);
   const auto &lp0 = candidatePair[0];
   const auto &lp1 = candidatePair[1];
   if (!IsSimpleLineLockedPair(lp0) || !IsSimpleLineLockedPair(lp1))
   {
      return {};
   };

   auto weakConn0 = getWeakConnectionVisibility(lp0.fieldMin, lp1.fieldMin);
   auto weakConn1 = getWeakConnectionVisibility(lp0.fieldMax, lp1.fieldMax);
   if (weakConn0.has_value() && weakConn1.has_value())
   {
      return XWing{value, lp0, *weakConn0, lp1, *weakConn1};
   }

   weakConn0 = getWeakConnectionVisibility(lp0.fieldMin, lp1.fieldMax);
   weakConn1 = getWeakConnectionVisibility(lp0.fieldMax, lp1.fieldMin);
   if (weakConn0.has_value() && weakConn1.has_value())
   {
      return XWing{value, lp0, *weakConn0, lp1, *weakConn1};
   }
   return {};
}

void StrategyXWing::collect(const FieldsInfo &finfo, FieldValues &result)
{
   const BilocationFields &blf = finfo.getBilocationFields();
   for (Value value : ValueAll)
   {
      const std::vector<OrderedFieldPair> lockedPairs = blf.get(value);
      if (lockedPairs.size() < 2)
      {
         continue;
      }
      Combinations<OrderedFieldPair> combinations(lockedPairs, 2);
      do
      {
         const auto xWing = isXWing(value, combinations());
         if (xWing.has_value())
         {
            collectCandidates(finfo, value, xWing.value(), result);
         }
      } while (combinations.next());
   }
}

std::string StrategyXWing::getName() const
{
   return GetName();
}
