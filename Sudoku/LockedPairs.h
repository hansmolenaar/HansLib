#pragma once

#include "Cell.h"
#include "FieldsInfo.h"
#include "OrderedFieldPair.h"
#include "SudokuDefines.h"

#include <span>

namespace Sudoku
{

class CandidatesGrid;

class LockedPair
{
 public:
   LockedPair(Value, Field, Field);
   Value getValue() const;
   Field operator[](int) const;
   OrderedFieldPair getCells() const;

   auto operator<=>(const LockedPair &) const = default;

 private:
   Value m_value = ValueUndefined;
   OrderedFieldPair m_fields;
};

class LockedPairs
{
 public:
   explicit LockedPairs(const FieldsInfo &);
   std::span<const LockedPair> getPairs(Value) const;

 private:
   std::array<std::vector<LockedPair>, NumValue + 1> m_lockedPairs;
};

} // namespace Sudoku

std::ostream &operator<<(std::ostream &, const Sudoku::LockedPair &);
std::ostream &operator<<(std::ostream &, const Sudoku::LockedPairs &);
