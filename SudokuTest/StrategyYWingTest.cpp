#include <gtest/gtest.h>

#include "CandidatesGrid.h"
#include "StrategyYWing.h"
#include "TestUtils.h"

using namespace Sudoku;

TEST(StrategyYWingTest, Strategy)
{
   StrategyYWing strategy;
   TestUtils::CheckStrategyInterface(strategy);
}

TEST(StrategyYWingTest, Basics)
{
   CandidatesGrid grid;

   grid.setCandidates(0, 0, {1, 2});
   grid.setCandidates(0, 8, {1, 3});
   grid.setCandidates(8, 0, {2, 3});

   StrategyYWing strategy;
   // TestUtils::ShowStrategy(strategy, grid);
   TestUtils::CheckStrategy(strategy, grid, {1, 0});
}

TEST(StrategyYWingTest, Example)
{
   CandidatesGrid grid;

   grid.setCandidates(0, 0, {1, 7});
   grid.setCandidates(0, 5, {1, 2});
   grid.setCandidates(2, 4, {2, 7});

   StrategyYWing strategy;
   // TestUtils::ShowStrategy(strategy, grid);
   TestUtils::CheckStrategy(strategy, grid, {5, 0});
}
