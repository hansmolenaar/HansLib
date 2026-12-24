#include <gtest/gtest.h>
#include <sstream>

#include "AlmostLockedSets.h"
#include "CandidatesGrid.h"
#include "FieldsInfo.h"
#include "Single.h"
#include "TestModels.h"

using namespace Sudoku;

TEST(AlmostLockedSetsTest, Full)
{
   const CandidatesGrid grid;
   const AlmostLockedSets sets(grid);
   ASSERT_TRUE(sets.get().empty());
}

TEST(AlmostLockedSetsTest, Solved)
{
   const CandidatesGrid grid = TestModels::getSolvedGrid();
   const AlmostLockedSets sets(grid);
   ASSERT_TRUE(sets.get().empty());
}

TEST(AlmostLockedSetsTest, Base)
{
   const Field field = 0;
   CandidatesGrid grid;
   grid.setCandidates(field, {1, 9});

   const AlmostLockedSets sets(grid);
   ASSERT_EQ(sets.get().size(), 1);
   const auto als = Utilities::Single(sets.get());
   ASSERT_EQ(Utilities::Single(als.getFields()), field);
}

TEST(AlmostLockedSetsTest, Base3)
{
   CandidatesGrid grid;
   grid.setCandidates(0, {1, 2});
   grid.setCandidates(42, {2, 3});
   grid.setCandidates(80, {3, 4});

   const AlmostLockedSets sets(grid);
   // std::cout << sets;
   ASSERT_EQ(sets.get().size(), 6);
}

TEST(AlmostLockedSetsTest, Base4)
{
   CandidatesGrid grid;
   grid.setCandidates(0, {1, 2});
   grid.setCandidates(42, {2, 3});
   grid.setCandidates(80, {1, 2});

   const AlmostLockedSets sets(grid);
   // std::cout << sets;
   ASSERT_EQ(sets.get().size(), 5);
}

TEST(AlmostLockedSetsTest, Base5)
{
   CandidatesGrid grid;
   grid.setCandidates(0, {1, 2});
   grid.setCandidates(41, {2, 3});
   grid.setCandidates(42, {2, 3});
   grid.setCandidates(80, {1, 2});

   const AlmostLockedSets sets(grid);
   // std::cout << sets;
   ASSERT_EQ(sets.get().size(), 8);
}

TEST(AlmostLockedSetsTest, General0)
{
   const std::string puzzle = "21.95...4.9..6..37...7...........3.892.....158.5...........2...68..1..4.1...47.96";
   auto grid = CandidatesGrid::FromString(puzzle);
   FieldsInfo finfo(grid);
   grid.update(finfo);
   const AlmostLockedSets sets(grid);
   // std::cout << grid;
   // std::cout << sets;
   ASSERT_EQ(sets.get().size(), 500);
}
