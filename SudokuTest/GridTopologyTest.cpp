#include <gtest/gtest.h>

#include "GridTopology.h"
#include "SudokuDefines.h"

using namespace Sudoku;

TEST(GridTopologyTest, GetVisibleFields)
{
   const GridTopology topology;
   for (Field field : Sudoku::FieldAll)
   {
      ASSERT_EQ(topology.getVisibleFields(field).count(), 20);
      ASSERT_EQ(topology.getVisibleFields(field, false).count(), 20);
      ASSERT_EQ(topology.getVisibleFields(field, true).count(), 21);
   }
}

TEST(GridTopologyTest, GetBoxFields)
{
   const GridTopology topology;
   for (Field field : Sudoku::FieldAll)
   {
      ASSERT_EQ(topology.getBoxFields(field).count(), 9);
   }
}

TEST(GridTopologyTest, VisibleLineFields)
{
   const GridTopology topology;
   for (Field field : Sudoku::FieldAll)
   {
      const auto fb = topology.getVisibleFields(field) & ~topology.getBoxFields(field);
      ASSERT_FALSE(fb.test(field));
      ASSERT_EQ(fb.count(), 12);
   }
}

TEST(GridTopologyTest, GetLLBoxFields)
{
   const GridTopology topology;
   FieldBits fields;
   FieldBits boxes = topology.getAllBoxFields(fields);
   ASSERT_TRUE(boxes.none());

   fields.set(0);
   boxes = topology.getAllBoxFields(fields);
   ASSERT_EQ(boxes.count(), 9);

   fields.set(1);
   boxes = topology.getAllBoxFields(fields);
   ASSERT_EQ(boxes.count(), 9);

   fields.set(8);
   boxes = topology.getAllBoxFields(fields);
   ASSERT_EQ(boxes.count(), 18);
}
