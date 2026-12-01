#pragma once

#include "OrderedFieldPair.h"
#include "OrderedValuePair.h"
#include "SudokuDefines.h"

#include <vector>

namespace Sudoku
{
class CandidatesGrid;

class BivalueFields
{
 public:
   explicit BivalueFields(const CandidatesGrid &);
   const std::vector<OrderedValuePair> &get() const;

   FieldBits getAllBivalueFields() const;
   FieldBits getFieldBitsContainingValue(Value) const;
   FieldBits getFieldBitsContainingValues(Value, Value) const;
   FieldBits getFieldBitsContaining(const OrderedValuePair &) const;

   std::vector<OrderedFieldPair> getFieldPairsContaining(const OrderedValuePair &) const;

 private:
   FieldBits m_bivalueFields;
   std::array<FieldBits, NumValue + 1> m_fieldBits;
   std::vector<OrderedValuePair> m_pairs;
};

} // namespace Sudoku

// std::ostream &operator<<(std::ostream &, const Sudoku::BivalueFields &);
