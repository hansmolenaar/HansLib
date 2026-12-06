#include <gtest/gtest.h>

#include "StrategyRectangleElimination.h"
#include "TestUtils.h"

using namespace Sudoku;

TEST(StrategyRectangleEliminationTest, Strategy)
{
   StrategyRectangleElimination strategy;
   TestUtils::CheckStrategyInterface(strategy);
}

TEST(StrategyRectangleEliminationTest, AnalyzeBox_row)
{
   const Field field = 0;
   FieldBits box;

   auto re = StrategyRectangleElimination::analyzeBox(field, box);
   ASSERT_FALSE(re.has_value());

   box.set(Cell::rowCol2Field(0, 8));
   re = StrategyRectangleElimination::analyzeBox(field, box);
   ASSERT_FALSE(re.has_value());

   box.set(Cell::rowCol2Field(0, 7));
   re = StrategyRectangleElimination::analyzeBox(field, box);
   ASSERT_FALSE(re.has_value());

   box.set(Cell::rowCol2Field(1, 7));
   re = StrategyRectangleElimination::analyzeBox(field, box);
   ASSERT_TRUE(re.has_value());
   ASSERT_EQ(re.value().line1.houseIndex, 0);
   ASSERT_EQ(re.value().line1.houseType, HouseType::Row);
   ASSERT_EQ(re.value().line2.houseIndex, 7);
   ASSERT_EQ(re.value().line2.houseType, HouseType::Col);

   box.set(Cell::rowCol2Field(2, 7));
   re = StrategyRectangleElimination::analyzeBox(field, box);
   ASSERT_TRUE(re.has_value());
   ASSERT_EQ(re.value().line1.houseIndex, 0);
   ASSERT_EQ(re.value().line1.houseType, HouseType::Row);
   ASSERT_EQ(re.value().line2.houseIndex, 7);

   box.set(Cell::rowCol2Field(2, 8));
   re = StrategyRectangleElimination::analyzeBox(field, box);
   ASSERT_FALSE(re.has_value());
}

TEST(StrategyRectangleEliminationTest, AnalyzeBox_col)
{
   const Field field = 0;
   FieldBits box;

   box.set(Cell::rowCol2Field(8, 1));
   box.set(Cell::rowCol2Field(8, 2));
   auto re = StrategyRectangleElimination::analyzeBox(field, box);
   ASSERT_FALSE(re.has_value());

   box.set(Cell::rowCol2Field(8, 0));
   re = StrategyRectangleElimination::analyzeBox(field, box);
   ASSERT_TRUE(re.has_value());
   ASSERT_EQ(re.value().line1.houseIndex, 0);
   ASSERT_EQ(re.value().line1.houseType, HouseType::Col);
   ASSERT_EQ(re.value().line2.houseIndex, 8);
   ASSERT_EQ(re.value().line2.houseType, HouseType::Row);

   box.set(Cell::rowCol2Field(6, 0));
   re = StrategyRectangleElimination::analyzeBox(field, box);
   ASSERT_TRUE(re.has_value());

   box.set(Cell::rowCol2Field(6, 2));
   re = StrategyRectangleElimination::analyzeBox(field, box);
   ASSERT_FALSE(re.has_value());
}

TEST(StrategyRectangleEliminationTest, AnalyzeBox_other)
{
   const GridTopology topology;
   const Field field = 0;
   FieldBits box = topology.getBoxFields(0);
   ASSERT_ANY_THROW(StrategyRectangleElimination::analyzeBox(field, box));

   box = topology.getBoxFields(80);
   auto re = StrategyRectangleElimination::analyzeBox(field, box);
   ASSERT_FALSE(re.has_value());

   box = topology.getBoxFields(8);
   re = StrategyRectangleElimination::analyzeBox(field, box);
   ASSERT_FALSE(re.has_value());
}
