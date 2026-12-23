#include <gtest/gtest.h>
#include <sstream>

#include "AlmostLockedSets.h"
#include "CandidatesGrid.h"
#include "Single.h"

using namespace Sudoku;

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
