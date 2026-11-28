#include <gtest/gtest.h>

#include "BivalueFields.h"
#include "CandidatesGrid.h"
#include "FieldsInfo.h"
#include "GridTopology.h"
#include "Link.h"
#include "OrderedValuePair.h"
#include "Single.h"

#include <algorithm>

using namespace Sudoku;
using namespace Utilities;

namespace str = std::ranges;

TEST(BivalueFieldsTest, Nade)
{
   const CandidatesGrid grid;
   const BivalueFields bvf(grid);
   ASSERT_TRUE(bvf.get().empty());
   ASSERT_TRUE(bvf.getFieldsContaining(9).empty());
   ASSERT_TRUE(bvf.getFieldsContaining(1, 9).empty());
   ASSERT_TRUE(bvf.getFieldsContaining(1, 2).empty());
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
   ASSERT_EQ(bvf.getFieldsContaining(1).size(), 4);
   ASSERT_EQ(bvf.getFieldsContaining(8).size(), 2);
   ASSERT_EQ(bvf.getFieldsContaining(9).size(), 2);
   ASSERT_EQ(bvf.getFieldsContaining(1, 9).size(), 2);
   ASSERT_EQ(bvf.getFieldsContaining(1, 8).size(), 2);
   ASSERT_EQ(bvf.getFieldsContaining(2, 8).size(), 0);
   ASSERT_EQ(bvf.getFieldPairsContaining(OrderedValuePair{1, 8}).size(), 1);
   ASSERT_EQ(bvf.getFieldPairsContaining(OrderedValuePair{1, 2}).size(), 0);
}

TEST(BivalueFieldsTest, Example2)
{
   CandidatesGrid grid;
   grid.setCandidates(0, 0, {1, 2});

   const BivalueFields bvf(grid);
   ASSERT_EQ(Single(bvf.get()), (OrderedValuePair(1, 2)));
   ASSERT_EQ(bvf.getFieldsContaining(OrderedValuePair{1, 8}).size(), 0);
   ASSERT_EQ(bvf.getFieldsContaining(OrderedValuePair{1, 2}).size(), 1);
   ASSERT_EQ(bvf.getFieldPairsContaining(OrderedValuePair{1, 2}).size(), 0);
}
