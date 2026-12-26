#include <gtest/gtest.h>
#include <sstream>

#include "Almost_LockedSets.h"
#include "CandidatesGrid.h"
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
