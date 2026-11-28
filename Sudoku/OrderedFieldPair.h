#pragma once

#include "SudokuDefines.h"

namespace Sudoku
{

struct OrderedFieldPair
{
   OrderedFieldPair(Field, Field);

   Field fieldMin;
   Field fieldMax;

   auto operator<=>(const OrderedFieldPair &) const = default;
};

} // namespace Sudoku
