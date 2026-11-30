#pragma once

#include "SudokuDefines.h"

namespace Sudoku
{

struct OrderedFieldPair
{
   // Fields must be visible to each other!
   OrderedFieldPair(Field, Field);

   Field fieldMin;
   Field fieldMax;

   auto operator<=>(const OrderedFieldPair &) const = default;
};

} // namespace Sudoku
