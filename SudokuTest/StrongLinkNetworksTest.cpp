#include <gtest/gtest.h>

#include "BilocationFields.h"
#include "BivalueFields.h"
#include "CandidatesGrid.h"
#include "GridTopology.h"
#include "Network.h"
#include "Single.h"
#include "StrongLinkNetworks.h"
#include "SudokuDefines.h"
#include "SudokuUtils.h"

using namespace Sudoku;
// using namespace SudokuUtils;
using namespace Utilities;

TEST(StrongLinkNetworksTest, EmptyList)
{
   const CandidatesGrid grid;
   const BilocationFields blf(grid, GridTopology());
   const BivalueFields bvf(grid);
   const StrongLinkNetworks networks(grid, blf, bvf, 9);
   ASSERT_TRUE(networks.get().empty());
}

TEST(StrongLinkNetworksTest, Single)
{
   CandidatesGrid grid;
   for (Index col = 1; col < 8; ++col)
   {
      grid.setCandidates(0, col, {1, 2, 3, 4, 5, 6, 7, 8});
   }
   const BilocationFields blf(grid, GridTopology());
   const BivalueFields bvf(grid);

   StrongLinkNetworks networks(grid, blf, bvf, 1);
   ASSERT_EQ(networks.get().size(), 0);

   networks = StrongLinkNetworks(grid, blf, bvf, 9);
   ASSERT_EQ(networks.get().size(), 1);
   const auto &network = Single(networks.get());
   const FieldBits fb = network.getFields();
   ASSERT_EQ(fb.count(), 2);
   ASSERT_TRUE(fb[0]);
   ASSERT_TRUE(fb[8]);
}

TEST(StrongLinkNetworksTest, Double)
{
   CandidatesGrid grid;
   for (Index col = 1; col < 8; ++col)
   {
      grid.setCandidates(0, col, {2, 3, 4, 5, 6, 7, 8});
   }
   grid.setCandidates(0, 0, {1, 9});
   grid.setCandidates(0, 8, {1, 9});
   // std::cout << grid;
   const BilocationFields blf(grid, GridTopology());
   const BivalueFields bvf(grid);

   StrongLinkNetworks networks(grid, blf, bvf, 1);
   ASSERT_EQ(networks.get().size(), 1);

   networks = StrongLinkNetworks(grid, blf, bvf, 9);
   ASSERT_EQ(networks.get().size(), 1);
}

TEST(StrongLinkNetworksTest, NetworkPair)
{
   CandidatesGrid grid;
   grid.setCandidates(0, 0, {1, 2});
   grid.setCandidates(0, 8, {1, 2});
   grid.setCandidates(8, 0, {1, 3});
   grid.setCandidates(8, 8, {1, 3});
   // std::cout << grid;
   const BilocationFields blf(grid, GridTopology());
   const BivalueFields bvf(grid);

   StrongLinkNetworks networks(grid, blf, bvf, 1);
   ASSERT_EQ(networks.get().size(), 2);

   networks = StrongLinkNetworks(grid, blf, bvf, 2);
   ASSERT_EQ(networks.get().size(), 1);

   networks = StrongLinkNetworks(grid, blf, bvf, 3);
   ASSERT_EQ(networks.get().size(), 1);
}

TEST(StrongLinkNetworksTest, Mix)
{
   CandidatesGrid grid;
   for (Index col = 1; col < 8; ++col)
   {
      grid.setCandidates(0, col, {1, 2, 3, 4, 5, 6, 7, 8});
   }
   grid.setCandidates(0, 8, {8, 9});
   grid.setCandidates(8, 8, {8, 9});

   const BilocationFields blf(grid, GridTopology());
   const BivalueFields bvf(grid);

   StrongLinkNetworks networks(grid, blf, bvf, 1);
   ASSERT_EQ(networks.get().size(), 0);

   networks = StrongLinkNetworks(grid, blf, bvf, 8);
   ASSERT_EQ(networks.get().size(), 1);
   auto network = Single(networks.get());
   FieldBits fb = network.getFields();
   ASSERT_EQ(fb.count(), 2);
   ASSERT_TRUE(fb[8]);
   ASSERT_TRUE(fb[80]);

   networks = StrongLinkNetworks(grid, blf, bvf, 9);
   ASSERT_EQ(networks.get().size(), 1);
   network = Single(networks.get());
   fb = network.getFields();
   ASSERT_EQ(fb.count(), 3);
   ASSERT_TRUE(fb[0]);
   ASSERT_TRUE(fb[8]);
   ASSERT_TRUE(fb[80]);
}

TEST(StrongLinkNetworksTest, Mix2)
{
   CandidatesGrid grid;
   for (Index col = 1; col < 8; ++col)
   {
      grid.setCandidates(0, col, {1, 2, 3, 4, 5, 6, 7});
      grid.setCandidates(6, col, {1, 2, 3, 4, 5, 6, 7});
   }
   grid.setCandidates(0, 0, {8, 9});
   grid.setCandidates(2, 2, {8, 9});
   grid.setCandidates(8, 2, {8, 9});
   grid.setCandidates(2, 6, {8, 9});
   grid.setCandidates(6, 0, {8, 9});
   // std::cout << grid;

   const BilocationFields blf(grid, GridTopology());
   const BivalueFields bvf(grid);

   StrongLinkNetworks networks(grid, blf, bvf, 9);
   ASSERT_EQ(networks.get().size(), 1);
   ASSERT_EQ(networks.get().at(0).getFields().count(), 7);
}
