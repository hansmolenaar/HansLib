#include <gtest/gtest.h>

#include "CandidatesGrid.h"
#include "FieldsInfo.h"
#include "StrategyRectangleElimination.h"
#include "TestUtils.h"

using namespace Sudoku;

TEST(StrategyRectangleEliminationTest, Strategy)
{
   StrategyRectangleElimination strategy;
   TestUtils::CheckStrategyInterface(strategy);
}

TEST(StrategyRectangleEliminationTest, OtherHouseType)
{
   ASSERT_EQ(OtherHouseLineType(HouseType::Row), HouseType::Col);
   ASSERT_EQ(OtherHouseLineType(HouseType::Col), HouseType::Row);
   ASSERT_ANY_THROW(OtherHouseLineType(HouseType::Box));
}

TEST(StrategyRectangleEliminationTest, AnalyzeBox_row)
{
   const Value value = 5;
   const Field field = 0;
   FieldBits box;

   auto re = StrategyRectangleElimination::analyzeBox(value, field, box);
   ASSERT_FALSE(re.has_value());

   box.set(Cell::rowCol2Field(0, 8));
   re = StrategyRectangleElimination::analyzeBox(value, field, box);
   ASSERT_FALSE(re.has_value());

   box.set(Cell::rowCol2Field(0, 7));
   re = StrategyRectangleElimination::analyzeBox(value, field, box);
   ASSERT_FALSE(re.has_value());

   box.set(Cell::rowCol2Field(1, 7));
   re = StrategyRectangleElimination::analyzeBox(value, field, box);
   ASSERT_TRUE(re.has_value());
   ASSERT_EQ(re.value().value, value);
   ASSERT_EQ(re.value().wing1, Cell::rowCol2Field(0, 0));
   ASSERT_EQ(re.value().line1, (House{HouseType::Row, 0}));
   ASSERT_EQ(re.value().line2, (House{HouseType::Col, 7}));
   ASSERT_EQ(re.value().boxToClear.houseType, HouseType::Box);
   ASSERT_EQ(re.value().boxToClear.houseIndex, 2);

   box.set(Cell::rowCol2Field(2, 7));
   re = StrategyRectangleElimination::analyzeBox(value, field, box);
   ASSERT_TRUE(re.has_value());
   ASSERT_EQ(re.value().value, value);
   ASSERT_EQ(re.value().line1.houseIndex, 0);
   ASSERT_EQ(re.value().line1.houseType, HouseType::Row);
   ASSERT_EQ(re.value().line2.houseIndex, 7);
   ASSERT_EQ(re.value().boxToClear.houseIndex, 2);

   box.set(Cell::rowCol2Field(2, 8));
   re = StrategyRectangleElimination::analyzeBox(value, field, box);
   ASSERT_FALSE(re.has_value());
}

TEST(StrategyRectangleEliminationTest, AnalyzeBox_col)
{
   const Value value = 4;
   const Field field = 0;
   FieldBits box;

   box.set(Cell::rowCol2Field(8, 1));
   box.set(Cell::rowCol2Field(8, 2));
   auto re = StrategyRectangleElimination::analyzeBox(value, field, box);
   ASSERT_FALSE(re.has_value());

   box.set(Cell::rowCol2Field(8, 0));
   re = StrategyRectangleElimination::analyzeBox(value, field, box);
   ASSERT_TRUE(re.has_value());
   ASSERT_EQ(re.value().value, value);
   ASSERT_EQ(re.value().line1, (House{HouseType::Col, 0}));
   ASSERT_EQ(re.value().line2, (House{HouseType::Row, 8}));
   ASSERT_EQ(re.value().boxToClear.houseIndex, 6);

   box.set(Cell::rowCol2Field(6, 0));
   re = StrategyRectangleElimination::analyzeBox(value, field, box);
   ASSERT_TRUE(re.has_value());

   box.set(Cell::rowCol2Field(6, 2));
   re = StrategyRectangleElimination::analyzeBox(value, field, box);
   ASSERT_FALSE(re.has_value());
}

TEST(StrategyRectangleEliminationTest, AnalyzeBox_other)
{
   const Value value = 9;
   const GridTopology topology;
   const Field field = 0;
   FieldBits box = topology.getBoxFields(0);
   ASSERT_ANY_THROW(StrategyRectangleElimination::analyzeBox(value, field, box));

   box = topology.getBoxFields(80);
   auto re = StrategyRectangleElimination::analyzeBox(value, field, box);
   ASSERT_FALSE(re.has_value());

   box = topology.getBoxFields(8);
   re = StrategyRectangleElimination::analyzeBox(value, field, box);
   ASSERT_FALSE(re.has_value());
}

TEST(StrategyRectangleEliminationTest, Examnple1)
{
   CandidatesGrid grid;
   grid.setCandidates(0, {1, 2});
   grid.setCandidates(8, {1, 2});
   grid.setCandidates(Cell::rowCol2Field(6, 6), {2, 3, 4, 5, 6, 7, 8});
   grid.setCandidates(Cell::rowCol2Field(6, 7), {2, 3, 4, 5, 6, 7, 8});
   grid.setCandidates(Cell::rowCol2Field(7, 6), {2, 3, 4, 5, 6, 7, 8});
   grid.setCandidates(Cell::rowCol2Field(7, 7), {2, 3, 4, 5, 6, 7, 8});
   grid.setCandidates(Cell::rowCol2Field(8, 6), {2, 3, 4, 5, 6, 7, 8});
   grid.setCandidates(Cell::rowCol2Field(8, 8), {2, 3, 4, 5, 6, 7, 8});

   const FieldsInfo finfo(grid);
   StrategyRectangleElimination strategy;

   // TestUtils::ShowStrategy(strategy, grid);
   TestUtils::CheckStrategy(strategy, grid, {1, 0});
}

TEST(StrategyRectangleEliminationTest, Examnple2)
{
   CandidatesGrid grid;
   grid.setCandidates(0, {7, 9});
   grid.setCandidates(8, {7, 9});
   grid.setCandidates(Cell::rowCol2Field(6, 6), {2, 3, 4, 5, 6, 7, 8});
   grid.setCandidates(Cell::rowCol2Field(6, 7), {2, 3, 4, 5, 6, 7, 8});
   grid.setCandidates(Cell::rowCol2Field(7, 6), {2, 3, 4, 5, 6, 7, 8});
   grid.setCandidates(Cell::rowCol2Field(7, 7), {2, 3, 4, 5, 6, 7, 8});
   grid.setCandidates(Cell::rowCol2Field(7, 6), {2, 3, 4, 5, 6, 7, 8});
   grid.setCandidates(Cell::rowCol2Field(8, 7), {2, 3, 4, 5, 6, 7, 8});
   FieldsInfo finfo(grid);
   grid.update(finfo);

   StrategyRectangleElimination strategy;
   // TestUtils::ShowStrategy(strategy, grid);
   TestUtils::CheckStrategy(strategy, grid, {1, 0});
}

TEST(StrategyRectangleEliminationTest, Examnple3)
{
   CandidatesGrid grid;
   grid.setCandidates(0, {1, 2});
   grid.setCandidates(8, {1, 2});

   grid.setCandidates(Cell::rowCol2Field(6, 1), {2, 3, 4, 5, 6, 7, 8});
   grid.setCandidates(Cell::rowCol2Field(6, 2), {2, 3, 4, 5, 6, 7, 8});
   grid.setCandidates(Cell::rowCol2Field(7, 1), {2, 3, 4, 5, 6, 7, 8});
   grid.setCandidates(Cell::rowCol2Field(7, 2), {2, 3, 4, 5, 6, 7, 8});

   grid.setCandidates(Cell::rowCol2Field(6, 6), {2, 3, 4, 5, 6, 7, 8});
   grid.setCandidates(Cell::rowCol2Field(6, 7), {2, 3, 4, 5, 6, 7, 8});
   grid.setCandidates(Cell::rowCol2Field(7, 6), {2, 3, 4, 5, 6, 7, 8});
   grid.setCandidates(Cell::rowCol2Field(7, 7), {2, 3, 4, 5, 6, 7, 8});
   FieldsInfo finfo(grid);

   StrategyRectangleElimination strategy;
   // TestUtils::ShowStrategy(strategy, grid);
   TestUtils::CheckStrategy(strategy, grid, {2, 0});
}

TEST(StrategyRectangleEliminationTest, Examnple4)
{
   CandidatesGrid grid;
   grid.setCandidates(0, {1, 2});
   grid.setCandidates(8, {1, 2});

   grid.setCandidates(Cell::rowCol2Field(5, 6), {2, 3, 4, 5, 6, 7, 8});
   grid.setCandidates(Cell::rowCol2Field(5, 7), {2, 3, 4, 5, 6, 7, 8});
   grid.setCandidates(Cell::rowCol2Field(4, 6), {2, 3, 4, 5, 6, 7, 8});
   grid.setCandidates(Cell::rowCol2Field(4, 7), {2, 3, 4, 5, 6, 7, 8});

   grid.setCandidates(Cell::rowCol2Field(6, 6), {2, 3, 4, 5, 6, 7, 8});
   grid.setCandidates(Cell::rowCol2Field(6, 7), {2, 3, 4, 5, 6, 7, 8});
   grid.setCandidates(Cell::rowCol2Field(7, 6), {2, 3, 4, 5, 6, 7, 8});
   grid.setCandidates(Cell::rowCol2Field(7, 7), {2, 3, 4, 5, 6, 7, 8});
   FieldsInfo finfo(grid);

   StrategyRectangleElimination strategy;
   // TestUtils::ShowStrategy(strategy, grid);
   TestUtils::CheckStrategy(strategy, grid, {2, 0});
}
