#include "StrategyNakedTuple.h"
#include "CandidatesGrid.h"
#include "FieldsInfo.h"
#include "LockedSets.h"
#include "Logging.h"
#include "SudokuDefines.h"
#include "SudokuUtils.h"

#include "boost/container/static_vector.hpp"

using namespace Sudoku;
using namespace Utilities;

namespace
{

std::string GetName()
{
   return "Naked tuple";
}

void AddSet(const FieldsInfo &finfo, const LockedSet &ls, FieldValues &fieldValues)
{
   const auto prvSize = fieldValues.size();
   for (Value value : ls.getValues())
   {
      boost::container::static_vector<Field, NumField> fields;

      // Collect the fields that would knock out one of the values in the Locked Set
      FieldBits fb;
      fb.flip();
      for (Field field : ls.getFields())
      {
         if (finfo.getGrid()[field].contains(value))
         {
            constexpr bool includeSelf = false;
            fb &= finfo.getTopology().getVisibleFields(field, includeSelf);
         }
      }
      fb &= finfo.getActiveFieldsWithValue(value);

      fieldValues.add(fb, value);
   }
   const auto curSize = fieldValues.size();
   if (Logging::getDoLog() && prvSize != curSize)
   {
      Logging logMessage;
      logMessage.strategyName = GetName();
      logMessage.numChanges = curSize - prvSize;
      logMessage.info << "Naked tuple with cells " << Logging::FieldsToString(ls.getFields());
      logMessage.info << " and values " << Logging::ValuesToString(ls.getValues());
      std::cout << logMessage;
   }
}

} // namespace

void StrategyNakedTuple::collect(const FieldsInfo &finfo, FieldValues &result)
{
   const LockedSets sets(finfo.getGrid(), finfo.getTopology());
   for (const auto &ls : sets.get())
   {
      AddSet(finfo, ls, result);
   }
}

std::string StrategyNakedTuple::getName() const
{
   return GetName();
}
