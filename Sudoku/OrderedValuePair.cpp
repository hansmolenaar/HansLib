
#include "OrderedValuePair.h"
#include "MyAssert.h"
#include <ostream>

using namespace Sudoku;

OrderedValuePair::OrderedValuePair(Value value1, Value value2)
{
   Utilities::MyAssert(value1 != value2);
   Utilities::MyAssert(value1 != ValueUndefined);
   Utilities::MyAssert(value2 != ValueUndefined);
   valueMin = std::min(value1, value2);
   valueMax = std::max(value1, value2);
}

std::ostream &operator<<(std::ostream &os, const Sudoku::OrderedValuePair &ovp)
{
   os << "(" << ovp.valueMin << ", " << ovp.valueMax << ")";
   return os;
}
