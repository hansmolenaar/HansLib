#include <gtest/gtest.h>

#include "BivalueFields.h"
#include "CandidatesGrid.h"
#include "OrderedValuePair.h"
#include "Single.h"

using namespace Sudoku;
using namespace Utilities;

TEST(BivalueFieldsTest, Nade)
{
   const CandidatesGrid grid;
   const BivalueFields bvf(grid);
   ASSERT_TRUE(bvf.get().empty());
   ASSERT_TRUE(bvf.getFieldBitsContainingValue(9).none());
   ASSERT_TRUE(bvf.getFieldBitsContainingValues(1, 9).none());
   ASSERT_TRUE(bvf.getFieldBitsContainingValues(1, 2).none());
   ASSERT_TRUE(bvf.getFieldPairsContaining(OrderedValuePair{1, 2}).empty());
}

TEST(BivalueFieldsTest, Example1)
{
   CandidatesGrid grid;
   grid.setCandidates(0, 0, {1, 9});
   grid.setCandidates(0, 8, {1, 9});
   grid.setCandidates(8, 0, {1, 8});
   grid.setCandidates(8, 8, {1, 8});

   const BivalueFields bvf(grid);
   ASSERT_EQ(bvf.get().size(), 2);
   ASSERT_EQ(bvf.getFieldBitsContainingValue(1).count(), 4);
   ASSERT_EQ(bvf.getFieldBitsContainingValue(8).count(), 2);
   ASSERT_EQ(bvf.getFieldBitsContainingValue(9).count(), 2);
   ASSERT_EQ(bvf.getFieldBitsContainingValues(1, 9).count(), 2);
   ASSERT_EQ(bvf.getFieldBitsContainingValues(1, 8).count(), 2);
   ASSERT_EQ(bvf.getFieldBitsContainingValues(2, 8).count(), 0);
   ASSERT_EQ(bvf.getFieldPairsContaining(OrderedValuePair{1, 8}).size(), 1);
   ASSERT_EQ(bvf.getFieldPairsContaining(OrderedValuePair{1, 2}).size(), 0);
}

TEST(BivalueFieldsTest, Example2)
{
   CandidatesGrid grid;
   grid.setCandidates(0, 0, {1, 2});

   const BivalueFields bvf(grid);
   ASSERT_EQ(Single(bvf.get()), (OrderedValuePair(1, 2)));
   ASSERT_EQ(bvf.getFieldBitsContaining(OrderedValuePair{1, 8}).count(), 0);
   ASSERT_EQ(bvf.getFieldBitsContaining(OrderedValuePair{1, 2}).count(), 1);
   ASSERT_EQ(bvf.getFieldPairsContaining(OrderedValuePair{1, 2}).size(), 0);
}
