#pragma once

#include "SudokuDefines.h"

namespace Sudoku
{

struct OrderedValuePair
{
   OrderedValuePair() = default;
   OrderedValuePair(Value, Value);

   Value valueMin = ValueUndefined;
   Value valueMax = ValueUndefined;

   auto operator<=>(const OrderedValuePair &) const = default;
};

} // namespace Sudoku
