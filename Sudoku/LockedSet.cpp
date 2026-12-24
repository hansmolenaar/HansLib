#include "LockedSet.h"
#include "CandidatesGrid.h"
#include "Logging.h"
#include "MyAssert.h"
#include "SudokuUtils.h"

#include <ostream>

using namespace Sudoku;
using namespace Utilities;
using namespace SudokuUtils;

LockedSet::LockedSet(const CandidatesGrid &grid, std::span<const Field> fields)
{
   MyAssert(fields.size() <= MaxNumField);
   m_fields.insert(m_fields.end(), fields.begin(), fields.end());

   ValueBits valueBits;
   for (auto field : fields)
   {
      valueBits |= grid[field].getValues();
   }
   const auto numValues = valueBits.count();
   MyAssert(numValues == fields.size(), "Not a locked set");
   m_values.resize(numValues);
   CopyValueBitsTo(valueBits, m_values.begin());
}

LockedSet::LockedSet(const CandidatesGrid &grid, Field field) : LockedSet(grid, std::span<Field>(&field, 1))
{
}

Value LockedSet::size() const
{
   return m_fields.size();
}

std::span<const Field> LockedSet::getFields() const
{
   return m_fields;
}

std::span<const Value> LockedSet::getValues() const
{
   return m_values;
}

std::ostream &operator<<(std::ostream &os, const Sudoku::LockedSet &als)
{
   os << Logging::ValuesToString(als.getValues());
   os << " => ";
   os << Logging::FieldsToString(als.getFields());
   return os;
}
