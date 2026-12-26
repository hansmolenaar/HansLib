#include <gtest/gtest.h>

#include "AlmostLockedSets.h"
#include "CandidatesGrid.h"
#include "FieldsInfo.h"
#include "GridTopology.h"
#include "Single.h"
#include "TestModels.h"

using namespace Sudoku;

TEST(AlmostLockedSetsTest, Full)
{
   const GridTopology gridTopology;
   const CandidatesGrid grid;
   const AlmostLockedSets sets(grid, gridTopology);
   ASSERT_TRUE(sets.get().empty());
}

TEST(AlmostLockedSetsTest, Solved)
{
   const GridTopology gridTopology;
   const CandidatesGrid grid = TestModels::getSolvedGrid();
   const AlmostLockedSets sets(grid, gridTopology);
   ASSERT_TRUE(sets.get().empty());
}

TEST(AlmostLockedSetsTest, Base)
{
   const GridTopology gridTopology;
   const Field field = 0;
   CandidatesGrid grid;
   grid.setCandidates(field, {1, 9});

   const AlmostLockedSets sets(grid, gridTopology);
   ASSERT_EQ(sets.get().size(), 1);
   const auto als = Utilities::Single(sets.get());
   ASSERT_EQ(Utilities::Single(als.getFields()), field);
}

TEST(AlmostLockedSetsTest, Base3)
{
   const GridTopology gridTopology;
   CandidatesGrid grid;
   grid.setCandidates(0, {1, 2});
   grid.setCandidates(3, {2, 3});
   grid.setCandidates(8, {3, 4});

   const AlmostLockedSets sets(grid, gridTopology);
   // std::cout << sets;
   ASSERT_EQ(sets.get().size(), 6);
}

TEST(AlmostLockedSetsTest, Base4)
{
   const GridTopology gridTopology;
   CandidatesGrid grid;
   grid.setCandidates(0, {1, 2});
   grid.setCandidates(2, {2, 3});
   grid.setCandidates(8, {1, 2});

   const AlmostLockedSets sets(grid, gridTopology);
   // std::cout << sets;
   ASSERT_EQ(sets.get().size(), 5);
}

TEST(AlmostLockedSetsTest, Base4a)
{
   const GridTopology gridTopology;
   CandidatesGrid grid;
   grid.setCandidates(0, {1, 2});
   grid.setCandidates(42, {2, 3});
   grid.setCandidates(80, {1, 2});

   const AlmostLockedSets sets(grid, gridTopology);
   // std::cout << sets;
   ASSERT_EQ(sets.get().size(), 3);
}

TEST(AlmostLockedSetsTest, Base5)
{
   const GridTopology gridTopology;
   CandidatesGrid grid;
   grid.setCandidates(0, {1, 2});
   grid.setCandidates(1, {2, 3});
   grid.setCandidates(2, {2, 3});
   grid.setCandidates(8, {1, 2});

   const AlmostLockedSets sets(grid, gridTopology);
   // std::cout << sets;
   ASSERT_EQ(sets.get().size(), 8);
}

TEST(AlmostLockedSetsTest, Base5a)
{
   const GridTopology gridTopology;
   CandidatesGrid grid;
   grid.setCandidates(0, {1, 2});
   grid.setCandidates(41, {2, 3});
   grid.setCandidates(42, {2, 3});
   grid.setCandidates(80, {1, 2});

   const AlmostLockedSets sets(grid, gridTopology);
   // std::cout << sets;
   ASSERT_EQ(sets.get().size(), 4);
}

TEST(AlmostLockedSetsTest, Base6)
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

   const AlmostLockedSets sets(grid, gridTopology);
   // std::cout << sets;
   ASSERT_EQ(sets.get().size(), AlmostLockedSet::MaxNumFields);
}

TEST(AlmostLockedSetsTest, Base7)
{
   const GridTopology gridTopology;
   CandidatesGrid grid;

   grid.setCandidates(0, {1});
   grid.setCandidates(1, {1, 2});
   grid.setCandidates(2, {1, 3});
   grid.setCandidates(3, {1, 2, 3});

   const AlmostLockedSets sets(grid, gridTopology);
   // std::cout << sets;
   ASSERT_EQ(sets.get().size(), 5);
}

TEST(AlmostLockedSetsTest, General0)
{
   const GridTopology gridTopology;
   const std::string puzzle = "21.95...4.9..6..37...7...........3.892.....158.5...........2...68..1..4.1...47.96";
   auto grid = CandidatesGrid::FromString(puzzle);
   FieldsInfo finfo(grid);
   grid.update(finfo);
   const AlmostLockedSets sets(grid, gridTopology);
   // std::cout << grid;
   // std::cout << sets;
   ASSERT_EQ(sets.get().size(), 68);
}
