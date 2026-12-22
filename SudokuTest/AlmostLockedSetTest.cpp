#include <compare>
#include <gtest/gtest.h>

#include "AlmostLockedSet.h"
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

TEST(AlmostLockedSetTest, Spaceship)
{
   CandidatesGrid grid;
   grid.setCandidates(0, {8, 9});
   grid.setCandidates(80, {1, 9});
   const AlmostLockedSet als(grid, std::vector<Field>{0, 80});
   const AlmostLockedSet als89(grid, std::vector<Field>{0});
   const AlmostLockedSet als19(grid, std::vector<Field>{80});

   ASSERT_EQ(als <=> als, std::strong_ordering::equivalent);
   ASSERT_EQ(als89 <=> als89, std::strong_ordering::equivalent);
   ASSERT_EQ(als19 <=> als19, std::strong_ordering::equivalent);

   ASSERT_EQ(als19 <=> als, std::strong_ordering::less);
   ASSERT_EQ(als <=> als19, std::strong_ordering::greater);

   ASSERT_EQ(als89 <=> als, std::strong_ordering::less);
   ASSERT_EQ(als <=> als89, std::strong_ordering::greater);

   ASSERT_EQ(als19 <=> als89, std::strong_ordering::less);
   ASSERT_EQ(als89 <=> als19, std::strong_ordering::greater);
}
