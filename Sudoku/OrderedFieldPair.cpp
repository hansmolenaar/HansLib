
#include "OrderedFieldPair.h"
#include "MyAssert.h"
#include "Visibility.h"
#include <ostream>

using namespace Sudoku;

OrderedFieldPair::OrderedFieldPair(Field field1, Field field2)
{
   Utilities::MyAssert(field1 != field2);
   Utilities::MyAssert(field1 != FieldUndefined);
   Utilities::MyAssert(field2 != FieldUndefined);
   Visibility::areVisible(field1, field2);
   fieldMin = std::min(field1, field2);
   fieldMax = std::max(field1, field2);
}

std::ostream &operator<<(std::ostream &os, const Sudoku::OrderedFieldPair &ofp)
{
   os << Cell::get(ofp.fieldMin) << " <=> " << Cell::get(ofp.fieldMax);
   return os;
}
