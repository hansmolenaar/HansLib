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
   const std::vector<Field> &getFieldsContaining(Value) const;
   FieldBits getFieldBitsContainingValue(Value) const;
   FieldBits getFieldBitsContainingValues(Value, Value) const;
   std::vector<Field> getFieldsContaining(Value, Value) const;
   std::vector<Field> getFieldsContaining(const OrderedValuePair &) const;
   std::vector<OrderedFieldPair> getFieldPairsContaining(const OrderedValuePair &) const;
   FieldBits getAllBivalueFields() const;

 private:
   FieldBits m_bivalueFields;
   std::array<std::vector<Field>, NumValue + 1> m_fields;
   std::array<FieldBits, NumValue + 1> m_fieldBits;
   std::vector<OrderedValuePair> m_pairs;
};

} // namespace Sudoku

// std::ostream &operator<<(std::ostream &, const Sudoku::BivalueFields &);
