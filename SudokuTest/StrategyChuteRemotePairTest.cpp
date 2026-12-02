#include <gtest/gtest.h>

#include "CandidatesGrid.h"
#include "StrategyChuteRemotePair.h"
#include "TestUtils.h"

using namespace Sudoku;

TEST(StrategyChuteRemotePairTest, Strategy)
{
   StrategyChuteRemotePair strategy;
   TestUtils::CheckStrategyInterface(strategy);
}

TEST(StrategyChuteRemotePairTest, Basics)
{
   CandidatesGrid grid;

   grid.setCandidates(0, 0, {1, 2});
   grid.setCandidates(2, 8, {1, 2});
   grid.setCandidates(1, 3, {1, 3, 4, 5});
   grid.setCandidates(1, 4, {1, 3, 4, 5});
   grid.setCandidates(1, 5, {1, 3, 4, 5});

   StrategyChuteRemotePair strategy;
   // TestUtils::ShowStrategy(strategy, grid);
   TestUtils::CheckStrategy(strategy, grid, {6, 0});
}

TEST(StrategyChuteRemotePairTest, WithSolvedValue)
{
   CandidatesGrid grid;

   grid.setCandidates(0, 0, {1, 2});
   grid.setCandidates(2, 8, {1, 2});
   grid.setCandidates(1, 3, {3, 4, 5});
   grid.setGiven(1, 4, 1);
   grid.setCandidates(1, 5, {3, 4, 5});

   StrategyChuteRemotePair strategy;
   // TestUtils::ShowStrategy(strategy, grid);
   TestUtils::CheckStrategy(strategy, grid, {6, 0});
}

TEST(StrategyChuteRemotePairTest, WithSolvedValues)
{
   CandidatesGrid grid;

   grid.setCandidates(0, 0, {1, 2});
   grid.setCandidates(2, 8, {1, 2});
   grid.setGiven(1, 3, 3);
   grid.setGiven(1, 4, 1);
   grid.setCandidates(1, 5, {4, 5});

   StrategyChuteRemotePair strategy;
   // TestUtils::ShowStrategy(strategy, grid);
   TestUtils::CheckStrategy(strategy, grid, {6, 0});
}

TEST(StrategyChuteRemotePairTest, DoubleElimination)
{
   CandidatesGrid grid;

   grid.setCandidates(0, 0, {1, 2});
   grid.setCandidates(2, 8, {1, 2});
   grid.setGiven(1, 3, 3);
   grid.setGiven(1, 4, 4);
   grid.setGiven(1, 5, 5);

   StrategyChuteRemotePair strategy;
   // TestUtils::ShowStrategy(strategy, grid);
   TestUtils::CheckStrategy(strategy, grid, {12, 0});
}
