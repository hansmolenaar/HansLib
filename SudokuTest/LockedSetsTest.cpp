#include <gtest/gtest.h>

#include "CandidatesGrid.h"
#include "FieldsInfo.h"
#include "GridTopology.h"
#include "LockedSets.h"
#include "Single.h"
#include "TestModels.h"

using namespace Sudoku;

TEST(LockedSetsTest, Full)
{
   const GridTopology gridTopology;
   const CandidatesGrid grid;
   const LockedSets sets(grid, gridTopology);
   ASSERT_TRUE(sets.get().empty());
}

TEST(LockedSetsTest, Solved)
{
   const GridTopology gridTopology;
   const CandidatesGrid grid = TestModels::getSolvedGrid();
   const LockedSets sets(grid, gridTopology);
   ASSERT_TRUE(sets.get().empty());
}

TEST(LockedSetsTest, Base)
{
   const GridTopology gridTopology;
   CandidatesGrid grid;
   grid.setCandidates(0, {1, 9});
   grid.setCandidates(10, {1, 9});

   const LockedSets sets(grid, gridTopology);
   ASSERT_EQ(sets.get().size(), 1);
   const auto ls = Utilities::Single(sets.get());
   ASSERT_EQ(ls.size(), 2);
   ASSERT_EQ(ls.getFields()[0], 0);
   ASSERT_EQ(ls.getFields()[1], 10);

   ASSERT_EQ(ls.getValues()[0], 1);
   ASSERT_EQ(ls.getValues()[1], 9);
}

TEST(LockedSetsTest, Base3)
{
   const GridTopology gridTopology;
   CandidatesGrid grid;
   grid.setCandidates(0, {1, 2});
   grid.setCandidates(3, {2, 3});
   grid.setCandidates(8, {1, 3});

   const LockedSets sets(grid, gridTopology);
   // std::cout << sets;
   ASSERT_EQ(sets.get().size(), 1);
}

TEST(LockedSetsTest, Base4)
{
   const GridTopology gridTopology;
   CandidatesGrid grid;
   grid.setCandidates(0, {1, 2});
   grid.setCandidates(2, {2, 3});
   grid.setCandidates(8, {1, 2});

   const LockedSets sets(grid, gridTopology);
   // std::cout << sets;
   ASSERT_EQ(sets.get().size(), 2);
}

TEST(LockedSetsTest, Base5)
{
   const GridTopology gridTopology;
   CandidatesGrid grid;
   grid.setCandidates(0, {1, 2});
   grid.setCandidates(1, {2, 3});
   grid.setCandidates(2, {2, 3});
   grid.setCandidates(8, {1, 2});

   const LockedSets sets(grid, gridTopology);
   // std::cout << sets;
   ASSERT_EQ(sets.get().size(), 6);
}

TEST(LockedSetsTest, Base6)
{
   const GridTopology gridTopology;
   CandidatesGrid grid;

   grid.setCandidates(0, {1});
   grid.setCandidates(1, {1, 2});
   grid.setCandidates(2, {1, 2, 3});
   grid.setCandidates(3, {1, 2, 3, 4});
   grid.setCandidates(4, {1, 2, 3, 4, 5});
   grid.setCandidates(5, {1, 2, 3, 4, 5, 6});
   grid.setCandidates(6, {1, 2, 3, 4, 5, 6, 7});
   grid.setCandidates(7, {1, 2, 3, 4, 5, 6, 7, 8});
   grid.setCandidates(8, {1, 2, 3, 4, 5, 6, 7, 8, 9});

   const LockedSets sets(grid, gridTopology);
   // std::cout << sets;
   ASSERT_EQ(sets.get().size(), 0);
}

TEST(LockedSetsTest, Base7)
{
   const GridTopology gridTopology;
   CandidatesGrid grid;

   grid.setCandidates(0, {1});
   grid.setCandidates(1, {1, 2});
   grid.setCandidates(2, {1, 3});
   grid.setCandidates(3, {1, 2, 3});

   const LockedSets sets(grid, gridTopology);
   // std::cout << sets;
   ASSERT_EQ(sets.get().size(), 1);
}

TEST(LockedSetsTest, General0)
{
   const GridTopology gridTopology;
   const std::string puzzle = "21.95...4.9..6..37...7...........3.892.....158.5...........2...68..1..4.1...47.96";
   auto grid = CandidatesGrid::FromString(puzzle);
   FieldsInfo finfo(grid);
   grid.update(finfo);
   const LockedSets sets(grid, gridTopology);
   // std::cout << grid;
   // std::cout << sets;
   ASSERT_EQ(sets.get().size(), 2);
}
