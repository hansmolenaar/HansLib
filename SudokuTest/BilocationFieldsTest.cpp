#include <gtest/gtest.h>

#include "BilocationFields.h"
#include "CandidatesGrid.h"
#include "FieldsInfo.h"
#include "GridTopology.h"
#include "Link.h"

#include <algorithm>

using namespace Sudoku;

namespace str = std::ranges;

namespace
{
CandidatesGrid getSimpleExample()
{
   CandidatesGrid result;
   for (Cell cell : Cell::getAll())
   {
      const bool bot_top = cell.row == 0 || cell.row == 8;
      const bool left_right = cell.col == 0 || cell.col == 8;
      if (bot_top != left_right)
      {
         result.removeCandidate(cell.field, 1);
      }
   }

   return result;
}
} // namespace

TEST(BilocationFieldsTest, SimpleExample)
{
   CandidatesGrid grid;
   for (Index idx = 1; idx < 8; ++idx)
   {
      grid.setCandidates(0, idx, {2, 3, 4, 5, 6, 7, 8});
      grid.setCandidates(idx, 8, {2, 3, 4, 5, 6, 7, 8});
   }
   const FieldsInfo finfo(grid);
   const BilocationFields blf(grid, finfo.getTopology());
   auto pairs = blf.get(1);
   ASSERT_EQ(pairs.size(), 2);
   ASSERT_EQ(pairs.front(), OrderedFieldPair(0, 8));
   ASSERT_EQ(pairs.back(), OrderedFieldPair(80, 8));

   pairs = blf.get(9);
   ASSERT_EQ(pairs.size(), 2);
   ASSERT_EQ(pairs.front(), OrderedFieldPair(0, 8));
   ASSERT_EQ(pairs.back(), OrderedFieldPair(80, 8));
}

TEST(BilocationFieldsTest, AnotherExample)
{
   CandidatesGrid grid;
   for (Index idx = 1; idx < 8; ++idx)
   {
      grid.setCandidates(0, idx, {2, 3, 4, 5, 6, 7, 8});
      grid.setCandidates(idx, 8, {2, 3, 4, 5, 6, 7, 9});
   }
   // std::cout << grid;

   const GridTopology topology;
   for (auto eqv : CandidatesGrid::getSymmetricEquivalents(grid))
   {
      const BilocationFields blf(eqv, topology);
      auto pairs = blf.get(1);
      ASSERT_EQ(pairs.size(), 2);
      pairs = blf.get(8);
      ASSERT_EQ(pairs.size(), 1);
      pairs = blf.get(9);
      ASSERT_EQ(pairs.size(), 1);
      for (Value v = 2; v < 8; ++v)
      {
         ASSERT_TRUE(blf.get(v).empty());
      }
   }
}

TEST(BilocationFieldsTest, Example3)
{
   const Value value = 1;
   const CandidatesGrid grid = getSimpleExample();
   FieldsInfo finfo(grid);
   const BilocationFields blf(grid, finfo.getTopology());
   const auto fields = blf.get(value);
   std::vector<Link> links(fields.size());
   str::transform(fields, links.begin(), [](const auto &blf) { return Link{blf, LinkType::Strong}; });

   ASSERT_EQ(links.size(), 4);
}
