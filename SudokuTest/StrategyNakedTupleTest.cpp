#include <gtest/gtest.h>

#include "CandidatesGrid.h"
#include "Cell.h"
#include "FieldsInfo.h"
#include "StrategyNakedTuple.h"
#include "SudokuDefines.h"
#include "Sweep.h"
#include "TestUtils.h"

using namespace Sudoku;

TEST(StrategyNakedTupleTest, Strategy)
{
   StrategyNakedTuple strategy;
   TestUtils::CheckStrategyInterface(strategy);
}

TEST(StrategyNakedTupleTest, Pair_1)
{
   CandidatesGrid grid;

   StrategyNakedTuple strategy;
   Sweep sweep(&strategy);

   grid.setCandidates(Cell::rowCol2Field(0, 0), {1, 2});
   grid.setCandidates(Cell::rowCol2Field(0, 1), {1, 2});

   TestUtils::CheckStrategy(strategy, grid, GridChange{26, 0});
}

TEST(StrategyNakedTupleTest, NakedPair_2)
{
   StrategyNakedTuple strategy;
   Sweep sweep(&strategy);
   CandidatesGrid grid;
   grid.setCandidates(Cell::rowCol2Field(0, 0), {2, 3});
   grid.setCandidates(Cell::rowCol2Field(1, 1), {3, 2});

   const FieldsInfo finfo(grid);
   TestUtils::CheckStrategy(strategy, grid, GridChange{14, 0});
}

TEST(StrategyNakedTupleTest, StrategyNakedPair_2)
{
   StrategyNakedTuple strategy;
   Sweep sweep(&strategy);
   CandidatesGrid grid;
   const Index row = 8;
   grid.setGiven(row, 2, 4);
   grid.setGiven(row, 4, 8);
   grid.setGiven(row, 5, 7);
   grid.setGiven(row, 8, 2);

   grid.setCandidates(Cell::rowCol2Field(row, 0), {1, 3, 6, 9});
   grid.setCandidates(Cell::rowCol2Field(row, 1), {1, 5});
   grid.setCandidates(Cell::rowCol2Field(row, 3), {3, 6, 9});
   grid.setCandidates(Cell::rowCol2Field(row, 6), {1, 5});
   grid.setCandidates(Cell::rowCol2Field(row, 7), {1, 6});

   const FieldsInfo finfo(grid);
   // TestUtils::ShowStrategy(strategy, grid);
   TestUtils::CheckStrategy(strategy, grid, {16, 1});
}

TEST(StrategyNakedTupleTest, StrategyNakedTuple_1)
{
   const std::array<Value, NumField> diagramValues = {
       4, 0, 0, 0, 0, 0, 9, 3, 8, 0, 3, 2, 0, 9, 4, 1, 0, 0, 0, 9, 5, 3, 0, 0, 2, 4, 0,
       3, 7, 0, 6, 0, 9, 0, 0, 4, 5, 2, 9, 0, 0, 1, 6, 7, 3, 6, 0, 4, 7, 0, 3, 0, 9, 0,
       9, 5, 7, 0, 0, 8, 3, 0, 0, 0, 0, 3, 9, 0, 0, 4, 0, 0, 2, 4, 0, 0, 3, 0, 7, 0, 9,
   };

   StrategyNakedTuple strategy;
   auto grid = CandidatesGrid::FromValues(diagramValues);
   FieldsInfo finfo(grid);
   grid.update(finfo);
   Field expect = 152;
   ASSERT_EQ(grid.getNumCandidates(), expect);
   // TestUtils::ShowStrategy(strategy, grid);

   TestUtils::CheckStrategy(strategy, grid, {21, 5});
}

TEST(StrategyNakedTupleTest, Box_222)
{
   CandidatesGrid grid;

   grid.setCandidates(Cell::rowCol2Field(6, 6), {1, 2});
   grid.setCandidates(Cell::rowCol2Field(7, 7), {2, 3});
   grid.setCandidates(Cell::rowCol2Field(8, 8), {3, 1});

   size_t expectNumCandidates = NumField * NumValue - 3 * 7;
   ASSERT_EQ(grid.getNumCandidates(), expectNumCandidates);

   StrategyNakedTuple strategy;
   FieldsInfo finfo(grid);
   // TestUtils::ShowStrategy(strategy, grid);
   TestUtils::CheckStrategy(strategy, grid, {18, 0});
}

TEST(StrategyNakedTupleTest, Row_222)
{
   CandidatesGrid grid;

   const Index row = 7;
   grid.setCandidates(Cell::rowCol2Field(row, 2), {1, 2});
   grid.setCandidates(Cell::rowCol2Field(row, 8), {2, 3});
   grid.setCandidates(Cell::rowCol2Field(row, 5), {3, 1});

   size_t expectNumCandidates = NumField * NumValue - 3 * 7;
   ASSERT_EQ(grid.getNumCandidates(), expectNumCandidates);

   StrategyNakedTuple strategy;
   FieldsInfo finfo(grid);

   TestUtils::CheckStrategy(strategy, grid, {18, 0});
}

TEST(StrategyNakedTupleTest, StrategyNakedTuple_223_a)
{
   CandidatesGrid grid;

   grid.setCandidates(Cell::rowCol2Field(6, 6), {4, 5});
   grid.setCandidates(Cell::rowCol2Field(7, 7), {5, 6});
   grid.setCandidates(Cell::rowCol2Field(8, 8), {6, 4, 5});

   size_t expectNumCandidates = NumField * NumValue - 2 * 7 - 6;

   ASSERT_EQ(grid.getNumCandidates(), expectNumCandidates);

   StrategyNakedTuple strategy;
   const FieldsInfo finfo(grid);
   // TestUtils::ShowStrategy(strategy, grid);

   TestUtils::CheckStrategy(strategy, grid, {18, 0});
}

TEST(StrategyNakedTupleTest, NakedQuartet_1)
{
   CandidatesGrid grid;

   grid.setGiven(2, 1, 9);
   grid.setCandidates(Cell::rowCol2Field(0, 0), {1, 5});
   grid.setCandidates(Cell::rowCol2Field(0, 1), {1, 2, 4, 5});
   grid.setCandidates(Cell::rowCol2Field(0, 2), {2, 4, 5, 7});
   grid.setCandidates(Cell::rowCol2Field(1, 0), {1, 5, 6, 8});
   grid.setCandidates(Cell::rowCol2Field(1, 1), {1, 5, 6, 8});
   grid.setCandidates(Cell::rowCol2Field(1, 2), {3, 5, 6, 7, 8});
   grid.setCandidates(Cell::rowCol2Field(2, 0), {1, 6});
   grid.setCandidates(Cell::rowCol2Field(2, 2), {4, 6});

   size_t expectNumCandidates = 676;

   ASSERT_EQ(grid.getNumCandidates(), expectNumCandidates);

   StrategyNakedTuple strategy;
   const FieldsInfo finfo(grid);
   // TestUtils::ShowStrategy(strategy, grid);
   TestUtils::CheckStrategy(strategy, grid, {13, 1});
}

TEST(StrategyNakedTupleTest, NakedQuartet_2)
{
   CandidatesGrid grid;

   grid.setCandidates(Cell::rowCol2Field(0, 0), {1, 2});
   grid.setCandidates(Cell::rowCol2Field(0, 3), {2, 3});
   grid.setCandidates(Cell::rowCol2Field(0, 6), {3, 4});
   grid.setCandidates(Cell::rowCol2Field(0, 8), {1, 2, 4});
   grid.setCandidates(Cell::rowCol2Field(0, 2), {1, 2, 4, 5});

   StrategyNakedTuple strategy;
   const FieldsInfo finfo(grid);
   // TestUtils::ShowStrategy(strategy, grid);

   TestUtils::CheckStrategy(strategy, grid, {25, 1});
}

TEST(StrategyNakedTupleTest, NakedBendedTriplet_1)
{
   CandidatesGrid grid;
   grid.setCandidates(Cell::rowCol2Field(6, 5), {6, 9});
   grid.setCandidates(Cell::rowCol2Field(7, 4), {5, 6, 9});
   grid.setCandidates(Cell::rowCol2Field(8, 4), {5, 6, 9});

   StrategyNakedTuple strategy;
   // TestUtils::ShowStrategy(strategy, grid);
   TestUtils::CheckStrategy(strategy, grid, {6 * 3 + 6, 0});
}
