#include <gtest/gtest.h>

#include "OrderedValuePair.h"

using namespace Sudoku;

TEST(OrderedValuePairTest, Constructor)
{
   const OrderedValuePair ofp(2, 1);
   ASSERT_EQ(ofp.valueMin, 1);
   ASSERT_EQ(ofp.valueMax, 2);

   ASSERT_ANY_THROW(OrderedValuePair(1, 1));
}
