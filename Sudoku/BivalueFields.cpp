#include "BivalueFields.h"
#include "CandidatesGrid.h"
#include "MyAssert.h"
#include "SudokuDefines.h"
#include "SudokuUtils.h"
#include "UniqueSorted.h"
#include "Visibility.h"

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
      m_bivalueFields.set(field);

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
      m_fieldBits[valuePair[0]].set(field);
      m_fieldBits[valuePair[1]].set(field);
   }
   UniqueSorted(m_pairs);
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

std::vector<Field> BivalueFields::getFieldsContaining(const OrderedValuePair &ovp) const
{
   return getFieldsContaining(ovp.valueMin, ovp.valueMax);
}

std::vector<OrderedFieldPair> BivalueFields::getFieldPairsContaining(const OrderedValuePair &ovp) const
{
   const auto &fields = getFieldsContaining(ovp);
   const size_t nFields = fields.size();
   std::vector<OrderedFieldPair> result;
   for (size_t n0 = 0; n0 < nFields; ++n0)
   {
      const Field f0 = fields[n0];
      for (size_t n1 = n0 + 1; n1 < nFields; ++n1)
      {
         const Field f1 = fields[n1];
         if (Visibility::areVisible(f0, f1))
         {
            result.emplace_back(f0, f1);
         }
      }
   }
   return result;
}
FieldBits BivalueFields::getAllBivalueFields() const
{
   return m_bivalueFields;
}

FieldBits BivalueFields::getFieldBitsContainingValue(Value value) const
{
   return m_fieldBits.at(value);
}

FieldBits BivalueFields::getFieldBitsContainingValues(Value value1, Value value2) const
{
   return getFieldBitsContainingValue(value1) & getFieldBitsContainingValue(value2);
}
