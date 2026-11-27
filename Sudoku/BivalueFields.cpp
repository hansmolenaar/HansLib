#include "BivalueFields.h"
#include "CandidatesGrid.h"
#include "MyAssert.h"
#include "SudokuDefines.h"
#include "SudokuUtils.h"
#include "UniqueSorted.h"

#include <algorithm>
#include <iterator>

namespace str = std::ranges;

using namespace Sudoku;
using namespace Utilities;

BivalueFields ::BivalueFields(const CandidatesGrid &grid)
{
   for (Field field : FieldAll)
   {
      const auto values = grid[field].getValues();
      if (values.count() != 2)
      {
         continue;
      }
      std::array<Value, 2> valuePair;
      size_t pos = 0;
      for (const Value value : SudokuUtils::ValueBitsToRange(values))
      {
         m_fields.at(value).push_back(field);
         valuePair.at(pos) = value;
         ++pos;
      }
      MyAssert(pos == 2);
      m_pairs.emplace_back(valuePair[0], valuePair[1]);
   }
   UniqueSorted(m_pairs);
   for (Value value : ValueAll)
   {
      str::sort(m_fields[value]);
   }
}

const std::vector<OrderedValuePair> &BivalueFields::get() const
{
   return m_pairs;
}

const std::vector<Field> &BivalueFields::getFieldsContaining(Value value) const
{
   return m_fields.at(value);
}

std::vector<Field> BivalueFields::getFieldsContaining(Value value1, Value value2) const
{
   std::vector<Field> result;
   str::set_intersection(m_fields.at(value1), m_fields.at(value2), std::back_inserter(result));
   return result;
}
