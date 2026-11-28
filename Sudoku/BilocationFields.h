#pragma once

#include "Link.h"
#include "OrderedFieldPair.h"
#include "SudokuDefines.h"

#include <vector>

namespace Sudoku
{
class CandidatesGrid;
class GridTopology;

class BilocationFields
{
 public:
   BilocationFields(const CandidatesGrid &, const GridTopology &);
   const std::vector<OrderedFieldPair> &get(Value) const;
   std::vector<Link> getLinks(Value) const;

 private:
   std::array<std::vector<OrderedFieldPair>, NumValue + 1> m_fields;
};

} // namespace Sudoku

// std::ostream &operator<<(std::ostream &, const Sudoku::BilocationFields &);
