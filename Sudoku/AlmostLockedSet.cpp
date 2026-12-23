#include "AlmostLockedSet.h"
#include "CandidatesGrid.h"
#include "Logging.h"
#include "MyAssert.h"
#include "SudokuUtils.h"

#include <ostream>

using namespace Sudoku;
using namespace Utilities;
using namespace SudokuUtils;

AlmostLockedSet::AlmostLockedSet(const CandidatesGrid &grid, std::span<const Field> fields)
{
   MyAssert(fields.size() <= MaxNumField);
   m_fields.insert(m_fields.end(), fields.begin(), fields.end());

   ValueBits valueBits;
   for (auto field : fields)
   {
      valueBits |= grid[field].getValues();
   }
   const auto numValues = valueBits.count();
   MyAssert(numValues == fields.size() + 1, "Not an almost locked set");
   m_values.resize(numValues);
   CopyValueBitsTo(valueBits, m_values.begin());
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

std::ostream &operator<<(std::ostream &os, const Sudoku::AlmostLockedSet &als)
{
   os << Logging::ValuesToString(als.getValues());
   os << " => ";
   os << Logging::FieldsToString(als.getFields());
   return os;
}
