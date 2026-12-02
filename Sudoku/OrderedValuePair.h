#pragma once

#include "SudokuDefines.h"

namespace Sudoku
{

struct OrderedValuePair
{
   OrderedValuePair(Value, Value);

   Value valueMin;
   Value valueMax;

   auto operator<=>(const OrderedValuePair &) const = default;
};

} // namespace Sudoku

std::ostream &operator<<(std::ostream &, const Sudoku::OrderedValuePair &);
