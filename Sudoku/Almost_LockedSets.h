#pragma once

#include "CandidatesGrid.h"
#include "Logging.h"
#include "MyAssert.h"
#include "SudokuDefines.h"
#include "SudokuUtils.h"

#include <boost/container/static_vector.hpp>
#include <vector>

namespace Sudoku
{
class GridTopology;

struct Almost_LockedSetsData
{
   const CandidatesGrid &grid;
   const std::vector<Field> &fields;
   const GridTopology &topology;
};

// N fields with N+0/1 values
template <Field F, Value EV> class Almost_LockedSet
{
 public:
   Almost_LockedSet(const CandidatesGrid &, Field);
   Almost_LockedSet(const CandidatesGrid &, std::span<const Field>);
   std::span<const Field> getFields() const;
   std::span<const Value> getValues() const;
   Value size() const;

   static constexpr Field MaxNumFields = F;
   static constexpr Value MaxNumValues = F + EV;

 private:
   boost::container::static_vector<Field, F> m_fields;
   boost::container::static_vector<Value, F + EV> m_values;
};

template <Field F, Value EV>
Almost_LockedSet<F, EV>::Almost_LockedSet(const CandidatesGrid &grid, std::span<const Field> fields)
{
   Utilities::MyAssert(fields.size() <= F);
   m_fields.insert(m_fields.end(), fields.begin(), fields.end());

   ValueBits valueBits;
   for (auto field : fields)
   {
      valueBits |= grid[field].getValues();
   }
   const auto numValues = valueBits.count();
   Utilities::MyAssert(numValues == fields.size() + EV, "Not an almost-locked set");
   m_values.resize(numValues);
   SudokuUtils::CopyValueBitsTo(valueBits, m_values.begin());
}

template <Field F, Value EV>
Almost_LockedSet<F, EV>::Almost_LockedSet(const CandidatesGrid &grid, Field field)
    : Almost_LockedSet<F, EV>(grid, std::span<Field>(&field, 1))
{
}

template <Field F, Value EV> Value Almost_LockedSet<F, EV>::Almost_LockedSet::size() const
{
   return m_fields.size();
}

template <Field F, Value EV> std::span<const Field> Almost_LockedSet<F, EV>::getFields() const
{
   return m_fields;
}

template <Field F, Value EV> std::span<const Value> Almost_LockedSet<F, EV>::getValues() const
{
   return m_values;
}

using AlmostLockedSet = Almost_LockedSet<3, 1>;

} // namespace Sudoku

template <Sudoku::Field F, Sudoku::Value EV>
std::ostream &operator<<(std::ostream &os, const Sudoku::Almost_LockedSet<F, EV> &set)
{
   os << Sudoku::Logging::ValuesToString(set.getValues());
   os << " => ";
   os << Sudoku::Logging::FieldsToString(set.getFields());
   return os;
}
