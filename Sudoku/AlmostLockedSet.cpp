#include "AlmostLockedSet.h"
#include "CandidatesGrid.h"
#include "MyAssert.h"
#include "SudokuUtils.h"
#include <compare>
#include <iterator>

using namespace Sudoku;
using namespace Utilities;
using namespace SudokuUtils;

AlmostLockedSet::AlmostLockedSet(const CandidatesGrid &grid, std::span<const Field> fields)
    : m_fields(fields.begin(), fields.end())
{
   ValueBits valueBits;
   for (auto field : fields)
   {
      valueBits |= grid[field].getValues();
   }
   const auto numValues = valueBits.count();
   MyAssert(numValues <= MaxNumField, "AlmostLockedSet too small");
   MyAssert(numValues <= fields.size() + 1, "Not an almost locked set");

   CopyValueBitsTo(valueBits, std::back_inserter(m_values));
}

AlmostLockedSet::AlmostLockedSet(const CandidatesGrid &grid, Field field)
    : AlmostLockedSet(grid, std::span<Field>(&field, 1))
{
}

Value AlmostLockedSet::size() const
{
   return m_fields.size();
}

std::span<const Field> AlmostLockedSet::getFields() const
{
   return m_fields;
}

std::span<const Value> AlmostLockedSet::getValues() const
{
   return m_values;
}

std::strong_ordering AlmostLockedSet::operator<=>(const AlmostLockedSet &other) const
{
   auto result = m_values.size() <=> other.m_values.size();
   if (result != std::strong_ordering::equivalent)
   {
      return result;
   }
   for (size_t n = 0; n < m_values.size(); ++n)
   {
      result = m_values[n] <=> other.m_values[n];
      if (result != std::strong_ordering::equivalent)
      {
         return result;
      }
   }
   return result;
}
