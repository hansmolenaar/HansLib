
#include "OrderedValuePair.h"
#include "MyAssert.h"

using namespace Sudoku;

OrderedValuePair::OrderedValuePair(Value value1, Value value2)
{
   Utilities::MyAssert(value1 != value2);
   Utilities::MyAssert(value1 != ValueUndefined);
   Utilities::MyAssert(value2 != ValueUndefined);
   valueMin = std::min(value1, value2);
   valueMax = std::max(value1, value2);
}
