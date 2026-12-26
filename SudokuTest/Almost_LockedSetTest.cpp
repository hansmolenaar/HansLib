#include <gtest/gtest.h>
#include <sstream>

#include "AlmostLockedSets.h"
#include "Almost_LockedSets.h"
#include "CandidatesGrid.h"
#include "LockedSets.h"
#include "Single.h"

using namespace Sudoku;

TEST(AlmostLockedSetTest, Base2)
{
   const Field field = 0;
   CandidatesGrid grid;
   grid.setCandidates(field, {1, 9});
   const AlmostLockedSet als(grid, field);
   ASSERT_EQ(als.size(), 1);
   ASSERT_EQ(Utilities::Single(als.getFields()), field);

   ASSERT_EQ(als.getValues().size(), 2);
   ASSERT_EQ(als.getValues()[0], 1);
   ASSERT_EQ(als.getValues()[1], 9);
}

TEST(AlmostLockedSetTest, Base3)
{
   CandidatesGrid grid;
   grid.setCandidates(0, {8, 9});
   grid.setCandidates(80, {1, 9});
   const AlmostLockedSet als(grid, std::vector<Field>{0, 80});
   ASSERT_EQ(als.size(), 2);

   ASSERT_EQ(als.getValues().size(), 3);
   ASSERT_EQ(als.getValues()[0], 1);
   ASSERT_EQ(als.getValues()[1], 8);
   ASSERT_EQ(als.getValues()[2], 9);
}

TEST(AlmostLockedSetTest, Errors)
{
   CandidatesGrid grid;
   ASSERT_ANY_THROW(AlmostLockedSet(grid, std::vector<Field>{0}));
   ASSERT_ANY_THROW(AlmostLockedSet(grid, std::vector<Field>{1, 2, 3, 4, 5, 6, 7, 8}));
}

TEST(AlmostLockedSetTest, Stream)
{
   const Field field = 0;
   CandidatesGrid grid;
   grid.setCandidates(field, {1, 9});

   AlmostLockedSet als(grid, field);
   std::stringstream os;
   os << als;
   ASSERT_EQ(os.str(), "{1 9} => ((r0, c0, b0 f0))");

   grid.setCandidates(80, {5, 9});
   als = AlmostLockedSet(grid, std::vector<Field>{0, 80});
   os = std::stringstream();
   os << als;
   ASSERT_EQ(os.str(), "{1 5 9} => ((r0, c0, b0 f0) (r8, c8, b8 f80))");
}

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
