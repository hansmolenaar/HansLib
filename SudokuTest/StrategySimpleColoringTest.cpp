#include <gtest/gtest.h>

#include "BilocationFields.h"
#include "BivalueFields.h"
#include "CandidatesGrid.h"
#include "FieldValue.h"
#include "FieldsInfo.h"
#include "GridChange.h"
#include "Network.h"
#include "Single.h"
#include "StrategySimpleColoring.h"
#include "StrongLinkNetworks.h"
#include "SudokuDefines.h"
#include "SudokuUtils.h"
#include "Sweep.h"
#include "TestUtils.h"

using namespace Sudoku;
using namespace Utilities;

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

}; // namespace

TEST(StrategySimpleColoringTest, Strategy)
{
   StrategySimpleColoring strategy;
   TestUtils::CheckStrategyInterface(strategy);
}

TEST(StrategySimpleColoringTest, BasicExample)
{
   const Value value = 1;
   CandidatesGrid grid = getSimpleExample();
   FieldsInfo finfo(grid);
   const BilocationFields blf(grid, finfo.getTopology());
   const BivalueFields bvf(grid);
   const StrongLinkNetworks strongLinks(grid, blf, bvf, value);
   const auto networks = strongLinks.get();
   const auto network = Single(networks);
   const auto coloring = Network::setColors(network);
   ASSERT_FALSE(coloring.empty());

   Field expect = 701;
   ASSERT_EQ(grid.getNumCandidates(), expect);
   const FieldBits ignore;
   FieldValues fieldValues;
   StrategySimpleColoring::collectSees2ColorsCandidates(finfo, value, network, coloring, ignore, fieldValues);
   ASSERT_TRUE(fieldValues.get().empty());
}

TEST(StrategySimpleColoringTest, Sees2Colors)
{
   Sweep sweep(Strategies::getMediumStrategies());

   const std::string puzzle = "1.85..4.6....7.9..53...4..7..1.6...8.9.4.8.7.8...5.6..7..1...69..6.8....9.4..62.5";
   auto grid = CandidatesGrid::FromString(puzzle);
   FieldsInfo finfo(grid);
   sweep.iterate(grid, finfo);

   StrategySimpleColoring strategy;
   // TestUtils::ShowStrategy(strategy, grid);
   TestUtils::CheckStrategy(strategy, grid, {2, 1});

   ASSERT_EQ(grid.getNumCandidates(), 131);
   Cell changedCell = Cell::getFromRowCol(4, 8);
   ASSERT_TRUE(grid[changedCell.field].contains(1));
   const auto change = Sweep(&strategy).singleSweep(grid, finfo);
   ASSERT_FALSE(grid[changedCell.field].contains(1));
   ASSERT_TRUE(change.numValuesChanged > 0);
   ASSERT_EQ(grid.getNumCandidates(), 129);
}

TEST(StrategySimpleColoringTest, TwiceInAUnit)
{
   Sweep sweep(Strategies::getMediumStrategies());
   StrategySimpleColoring strategySimpleColoring;
   const std::string str = "2..9.....8..5.3....547.6..2..8.....9.97...42.1.....3..3..1.589....8.2..3.....7..5";
   CandidatesGrid grid = CandidatesGrid::FromString(str);
   FieldsInfo finfo(grid);
   sweep.iterate(grid, finfo);

   const Value value = 4; // 6
   const BilocationFields blf(grid, finfo.getTopology());
   const BivalueFields bvf(grid);
   const StrongLinkNetworks strongLinks(grid, blf, bvf, value);
   const auto networks = strongLinks.get();
   FieldValues fieldValues;
   for (const auto &network : networks)
   {
      const auto coloring = Network::setColors(network);

      StrategySimpleColoring::collectTwiceInAUnit(finfo, value, network, coloring, fieldValues);
   }
   ASSERT_EQ(fieldValues.size(), 4);
   TestUtils::CheckFieldValues(grid, fieldValues);

   StrategySimpleColoring strategy;
   // TestUtils::ShowStrategy(strategy, grid);
   TestUtils::CheckStrategy(strategy, grid, {7, 4});
}

TEST(StrategySimpleColoringTest, SingleColorEmptiesHouseExample1)
{
   StrategySimpleColoring strategySimpleColoring;

   CandidatesGrid grid;
   grid.setGiven(Cell::rowCol2Field(0, 3), 7);
   grid.setGiven(Cell::rowCol2Field(0, 6), 5);

   grid.setGiven(Cell::rowCol2Field(1, 0), 3);
   grid.setGiven(Cell::rowCol2Field(1, 5), 1);
   grid.setGiven(Cell::rowCol2Field(1, 6), 4);
   grid.setGiven(Cell::rowCol2Field(1, 8), 7);

   grid.setGiven(Cell::rowCol2Field(2, 0), 7);
   grid.setGiven(Cell::rowCol2Field(2, 1), 1);
   grid.setGiven(Cell::rowCol2Field(2, 7), 6);

   grid.setGiven(Cell::rowCol2Field(3, 3), 1);
   grid.setGiven(Cell::rowCol2Field(3, 4), 8);
   grid.setGiven(Cell::rowCol2Field(3, 5), 5);

   grid.setGiven(Cell::rowCol2Field(4, 0), 5);
   grid.setGiven(Cell::rowCol2Field(4, 3), 9);
   grid.setGiven(Cell::rowCol2Field(4, 4), 2);
   grid.setGiven(Cell::rowCol2Field(4, 5), 4);
   grid.setGiven(Cell::rowCol2Field(4, 8), 3);

   grid.setGiven(Cell::rowCol2Field(5, 3), 3);
   grid.setGiven(Cell::rowCol2Field(5, 4), 6);
   grid.setGiven(Cell::rowCol2Field(5, 5), 7);
   grid.setGiven(Cell::rowCol2Field(5, 8), 5);

   grid.setGiven(Cell::rowCol2Field(6, 1), 6);
   grid.setGiven(Cell::rowCol2Field(6, 4), 7);
   grid.setGiven(Cell::rowCol2Field(6, 6), 2);
   grid.setGiven(Cell::rowCol2Field(6, 7), 5);

   grid.setGiven(Cell::rowCol2Field(7, 2), 7);
   grid.setGiven(Cell::rowCol2Field(7, 3), 5);
   grid.setGiven(Cell::rowCol2Field(7, 8), 8);

   grid.setGiven(Cell::rowCol2Field(8, 1), 5);
   grid.setGiven(Cell::rowCol2Field(8, 2), 4);
   grid.setGiven(Cell::rowCol2Field(8, 5), 2);

   FieldsInfo finfo(grid);
   grid.update(finfo);
   auto expect = 207;
   ASSERT_EQ(grid.getNumCandidates(), expect);

   const Value value = 6;
   const BilocationFields blf(grid, finfo.getTopology());
   const BivalueFields bvf(grid);
   const StrongLinkNetworks strongLinks(grid, blf, bvf, value);
   const auto networks = strongLinks.get();

   ASSERT_EQ(networks.size(), 4);
   FieldValues fieldValues;
   for (const auto &network : networks)
   {
      const auto coloring = Network::setColors(network);
      const auto coloredFields = network.getFields();

      StrategySimpleColoring::collectOneColorEmptiesHouse(finfo, value, network, coloring, coloredFields, fieldValues);
   }
   TestUtils::CheckFieldValues(grid, fieldValues);
   ASSERT_EQ(fieldValues.size(), 4);

   StrategySimpleColoring strategy;
   // TestUtils::ShowStrategy(strategy, grid);
   TestUtils::CheckStrategy(strategy, grid, {5, 1});
}

TEST(StrategySimpleColoringTest, SingleColorEmptiesHouseExample2)
{
   StrategySimpleColoring strategySimpleColoring;

   CandidatesGrid grid;

   grid.setGiven(Cell::rowCol2Field(0, 3), 5);
   grid.setGiven(Cell::rowCol2Field(0, 4), 1);
   grid.setGiven(Cell::rowCol2Field(0, 5), 4);
   grid.setGiven(Cell::rowCol2Field(0, 6), 8);
   grid.setGiven(Cell::rowCol2Field(0, 7), 9);
   grid.setGiven(Cell::rowCol2Field(0, 8), 7);

   grid.setGiven(Cell::rowCol2Field(1, 0), 5);
   grid.setGiven(Cell::rowCol2Field(1, 1), 1);
   grid.setGiven(Cell::rowCol2Field(1, 2), 9);
   grid.setGiven(Cell::rowCol2Field(1, 6), 6);
   grid.setGiven(Cell::rowCol2Field(1, 7), 4);
   grid.setGiven(Cell::rowCol2Field(1, 8), 2);

   grid.setGiven(Cell::rowCol2Field(2, 0), 8);
   grid.setGiven(Cell::rowCol2Field(2, 1), 4);
   grid.setGiven(Cell::rowCol2Field(2, 2), 7);
   grid.setGiven(Cell::rowCol2Field(2, 3), 9);
   grid.setGiven(Cell::rowCol2Field(2, 4), 6);
   grid.setGiven(Cell::rowCol2Field(2, 5), 2);
   grid.setGiven(Cell::rowCol2Field(2, 6), 1);
   grid.setGiven(Cell::rowCol2Field(2, 7), 3);
   grid.setGiven(Cell::rowCol2Field(2, 8), 5);

   grid.setGiven(Cell::rowCol2Field(3, 3), 6);
   grid.setGiven(Cell::rowCol2Field(3, 4), 8);
   grid.setGiven(Cell::rowCol2Field(3, 5), 7);
   grid.setGiven(Cell::rowCol2Field(3, 7), 5);
   grid.setGiven(Cell::rowCol2Field(3, 8), 1);

   grid.setGiven(Cell::rowCol2Field(4, 0), 1);
   grid.setGiven(Cell::rowCol2Field(4, 1), 7);
   grid.setGiven(Cell::rowCol2Field(4, 2), 8);
   grid.setGiven(Cell::rowCol2Field(4, 4), 5);
   grid.setGiven(Cell::rowCol2Field(4, 6), 4);

   grid.setGiven(Cell::rowCol2Field(5, 1), 6);
   grid.setGiven(Cell::rowCol2Field(5, 2), 5);
   grid.setGiven(Cell::rowCol2Field(5, 3), 4);
   grid.setGiven(Cell::rowCol2Field(5, 5), 1);
   grid.setGiven(Cell::rowCol2Field(5, 6), 7);
   grid.setGiven(Cell::rowCol2Field(5, 7), 8);

   grid.setGiven(Cell::rowCol2Field(6, 0), 7);
   grid.setGiven(Cell::rowCol2Field(6, 3), 1);
   grid.setGiven(Cell::rowCol2Field(6, 5), 5);
   grid.setGiven(Cell::rowCol2Field(6, 8), 8);

   grid.setGiven(Cell::rowCol2Field(7, 1), 8);
   grid.setGiven(Cell::rowCol2Field(7, 2), 3);
   grid.setGiven(Cell::rowCol2Field(7, 6), 5);
   grid.setGiven(Cell::rowCol2Field(7, 7), 1);
   grid.setGiven(Cell::rowCol2Field(7, 8), 4);

   grid.setGiven(Cell::rowCol2Field(8, 1), 5);
   grid.setGiven(Cell::rowCol2Field(8, 2), 1);
   grid.setGiven(Cell::rowCol2Field(8, 7), 7);

   grid.checkValidSudoku();
   FieldsInfo finfo(grid);
   grid.update(finfo);

   ASSERT_TRUE(grid[Cell::rowCol2Field(5, 0)].contains(2));
   ASSERT_TRUE(grid[Cell::rowCol2Field(4, 3)].contains(2));
   ASSERT_TRUE(grid[Cell::rowCol2Field(3, 6)].contains(2));
   ASSERT_TRUE(grid[Cell::rowCol2Field(6, 7)].contains(2));

   Field expect = 137;
   ASSERT_EQ(grid.getNumCandidates(), expect);
   const Value value = 2;
   const BilocationFields blf(grid, finfo.getTopology());
   const BivalueFields bvf(grid);
   const StrongLinkNetworks strongLinks(grid, blf, bvf, value);
   const auto networks = strongLinks.get();
   ASSERT_EQ(networks.size(), 1);
   const auto &network = networks.front();
   const auto coloring = Network::setColors(network);
   const auto coloredFields = network.getFields();
   FieldValues fieldValues;
   StrategySimpleColoring::collectOneColorEmptiesHouse(finfo, value, network, coloring, coloredFields, fieldValues);
   ASSERT_EQ(fieldValues.size(), 4);
   expect -= 4;

   StrategySimpleColoring strategy;
   // TestUtils::ShowStrategy(strategy, grid);
   TestUtils::CheckStrategy(strategy, grid, {5, 2});

   grid.apply(fieldValues, finfo);
   ASSERT_EQ(grid.getNumCandidates(), expect);

   ASSERT_FALSE(grid[Cell::rowCol2Field(5, 0)].contains(2));
   ASSERT_FALSE(grid[Cell::rowCol2Field(4, 3)].contains(2));
   ASSERT_FALSE(grid[Cell::rowCol2Field(3, 6)].contains(2));
   ASSERT_FALSE(grid[Cell::rowCol2Field(6, 7)].contains(2));
}

#if false
TEST(StrategySimpleColoringTest, FindColorEmptiesHouse)
{
   std::ifstream file("/home/hans/src/Top_50K_Toughest.txt");
   StrategySimpleColoring strategySimpleColoring;

   // String to store each line of the file.
   std::string line;

   if (file.is_open())
   {
      // Read each line from the file and store it in the
      // 'line' variable.
      while (getline(file, line))
      {
         CandidatesGrid grid = CandidatesGrid::FromString(line.substr(0, NumField), '0');
         grid.update();
         std::cout << line << "\n";
         strategySimpleColoring.sweep(grid);
      }

      // Close the file stream once all lines have been
      // read.
      file.close();
   }
   else
   {
      // Print an error message to the standard error
      // stream if the file cannot be opened.
      std::cerr << "Unable to open file!" << std::endl;
   }
}
#endif
