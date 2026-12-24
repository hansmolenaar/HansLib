#include <gtest/gtest.h>
#include <sstream>

#include "CandidatesGrid.h"
#include "LockedSet.h"
#include "Single.h"

using namespace Sudoku;

TEST(LockedSetTest, Base2)
{
   CandidatesGrid grid;
   grid.setCandidates(0, {1, 9});
   grid.setCandidates(8, {1, 9});
   const LockedSet ls(grid, std::vector<Field>{0, 8});
   ASSERT_EQ(ls.size(), 2);
   ASSERT_EQ(ls.getFields()[0], 0);
   ASSERT_EQ(ls.getFields()[1], 8);

   ASSERT_EQ(ls.getValues().size(), 2);
   ASSERT_EQ(ls.getValues()[0], 1);
   ASSERT_EQ(ls.getValues()[1], 9);
}

TEST(LockedSetTest, Base3)
{
   CandidatesGrid grid;
   grid.setCandidates(0, {8, 9});
   grid.setCandidates(3, {1, 8, 9});
   grid.setCandidates(6, {1, 9});
   const LockedSet ls(grid, std::vector<Field>{0, 3, 6});
   ASSERT_EQ(ls.size(), 3);

   ASSERT_EQ(ls.getValues().size(), 3);
   ASSERT_EQ(ls.getValues()[0], 1);
   ASSERT_EQ(ls.getValues()[1], 8);
   ASSERT_EQ(ls.getValues()[2], 9);
}

TEST(LockedSetTest, Errors)
{
   CandidatesGrid grid;
   ASSERT_ANY_THROW(LockedSet(grid, std::vector<Field>{0}));
   ASSERT_ANY_THROW(LockedSet(grid, std::vector<Field>{1, 2, 3, 4, 5, 6, 7, 8}));
}

TEST(LockedSetTest, Stream)
{
   CandidatesGrid grid;
   grid.setCandidates(1, {1, 9});
   grid.setCandidates(11, {1, 9});

   LockedSet ls(grid, std::vector<Field>{1, 11});
   std::stringstream os;
   os << ls;
   ASSERT_EQ(os.str(), "{1 9} => ((r0, c1, b0 f1) (r1, c2, b0 f11))");
}
