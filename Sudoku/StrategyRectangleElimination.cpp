#include "StrategyRectangleElimination.h"
#include <string>

using namespace Sudoku;

namespace
{
std::string GetName()
{
   return "Rectangle Elimination";
}
}; // namespace

std::string StrategyRectangleElimination::getName() const
{
   return GetName();
}

void StrategyRectangleElimination::collect(const FieldsInfo &, FieldValues &)
{
   // Loop over all values
   // Loop over all stong link networks for that value
   // Divide fields of network in 2 groups according to color
   //  Loop over over fields in networ
   //       Find fields with value that are visible, but not in any network box
   //         Analyze all the boxes: which fields with value are not on the line? Note 1 <= n <= 2. Are they all on the
   //         same perpendicular line? If so, store that perp line.
   //           Find field values on that perp line that : are not in the intersection box and  not in any network box.
   //             Is a field value visible to a field in the network with a different color? If so, we are in business:
   //             mark it for elimination
}
