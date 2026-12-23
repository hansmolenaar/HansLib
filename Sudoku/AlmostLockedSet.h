#pragma once

#include "SudokuDefines.h"

#include <boost/container/static_vector.hpp>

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

   static constexpr Value MaxNumField = 3;
   static constexpr Value MaxNumValues = MaxNumField + 1;

 private:
   boost::container::static_vector<Field, MaxNumField> m_fields;
   boost::container::static_vector<Value, NumValue> m_values;
};

} // namespace Sudoku

std::ostream &operator<<(std::ostream &, const Sudoku::AlmostLockedSet &);
