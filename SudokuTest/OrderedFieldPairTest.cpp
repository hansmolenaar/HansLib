#include <gtest/gtest.h>

#include "OrderedFieldPair.h"
#include "SudokuDefines.h"

using namespace Sudoku;

TEST(OrderedFieldPairTest, Constructor)
{
   const OrderedFieldPair ofp(2, 1);
   ASSERT_EQ(ofp.fieldMin, 1);
   ASSERT_EQ(ofp.fieldMax, 2);

   ASSERT_ANY_THROW(OrderedFieldPair(1, 1));
   ASSERT_ANY_THROW(OrderedFieldPair(1, FieldUndefined));
   ASSERT_ANY_THROW(OrderedFieldPair(FieldUndefined, 2));
}
