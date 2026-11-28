#pragma once

#include "Cell.h"

namespace Sudoku
{

struct OrderedFieldPair;

// Ordered pair of cells? cell1 < cell2
struct Link
{
   Link() = default;
   Link(const Cell &, const Cell &, LinkType);
   Link(const OrderedFieldPair &, LinkType);
   Cell cellMin;
   Cell cellMax;
   LinkType type;

   auto operator<=>(const Link &) const = default;
};

} // namespace Sudoku

std::ostream &operator<<(std::ostream &, const Sudoku::Link &);
