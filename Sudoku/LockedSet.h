#pragma once

#include "SudokuDefines.h"

#include <boost/container/static_vector.hpp>

#include <span>

namespace Sudoku
{
class CandidatesGrid;

// N fields with N values
class LockedSet
{
 public:
   LockedSet(const CandidatesGrid &, Field);
   LockedSet(const CandidatesGrid &, std::span<const Field>);
   std::span<const Field> getFields() const;
   std::span<const Value> getValues() const;
   Value size() const;

   static constexpr Value MaxNumField = 4;
   static constexpr Value MaxNumValues = MaxNumField;

 private:
   boost::container::static_vector<Field, MaxNumField> m_fields;
   boost::container::static_vector<Value, NumValue> m_values;
};

} // namespace Sudoku

std::ostream &operator<<(std::ostream &, const Sudoku::LockedSet &);
