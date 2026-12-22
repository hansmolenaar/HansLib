#pragma once

#include "SudokuDefines.h"

#include <boost/container/static_vector.hpp>

#include <compare>
#include <span>

namespace Sudoku
{
class CandidatesGrid;

// N fields with N+1 values
class AlmostLockedSet
{
 public:
   AlmostLockedSet(const CandidatesGrid &, Field);
   AlmostLockedSet(const CandidatesGrid &, std::span<const Field>);
   std::span<const Field> getFields() const;
   std::span<const Value> getValues() const;
   Value size() const;
   std::strong_ordering operator<=>(const AlmostLockedSet &) const;

 private:
   static constexpr Field MaxNumField = 3;
   boost::container::static_vector<Field, MaxNumField> m_fields;
   boost::container::static_vector<Value, NumValue> m_values;
};

} // namespace Sudoku

// std::ostream &operator<<(std::ostream &, const Sudoku::AlmostLockedSet&);
