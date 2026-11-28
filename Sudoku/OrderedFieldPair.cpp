
#include "OrderedFieldPair.h"
#include "MyAssert.h"

using namespace Sudoku;

OrderedFieldPair::OrderedFieldPair(Field field1, Field field2)
{
   Utilities::MyAssert(field1 != field2);
   Utilities::MyAssert(field1 != FieldUndefined);
   Utilities::MyAssert(field2 != FieldUndefined);
   fieldMin = std::min(field1, field2);
   fieldMax = std::max(field1, field2);
}
