#include <gtest/gtest.h>

#include "FieldsInfo.h"
#include "IStrategy.h"
#include "Logging.h"
#include "Strategies.h"
#include "Sweep.h"
#include "TestModels.h"

using namespace Sudoku;
using namespace Utilities;

TEST(StrategiesTest, Simple)
{
   Sweep sweep(Strategies::getSimpleStrategies());
   auto grid = TestModels::getSimplePuzzles().at(10);
   FieldsInfo finfo(grid);
   grid.update(finfo);
   // Logging::setDoLog(true);
   sweep.iterate(grid, finfo);
   // Logging::setDoLog(false);
   ASSERT_TRUE(grid.isSolved());
}

TEST(StrategiesTest, All)
{
   auto allStrategies = Strategies::getAllStrategies();
#if false
   for (const auto *s : allStrategies.get())
   {
      std::cout << s->getName() << "\n";
   }
#endif
   ASSERT_EQ(allStrategies.get().size(), 10);
}

#if false
TEST(StrategiesTest, HardDebug)
{
   const auto strings = TestModels::getHardPuzzlesInStringFormat();
   auto allStrategies = Strategies::getAllStrategies();
   Sweep sweep(std::move(allStrategies));

   // const std::string puzzle = "21.95...4.9..6..37...7...........3.892.....158.5...........2...68..1..4.1...47.96";
   for (auto puzzle : strings)
   {
      std::cout << puzzle << "\n";
      auto grid = CandidatesGrid::FromString(puzzle);
      FieldsInfo finfo(grid);
      grid.update(finfo);
      Logging::setDoLog(true);
      sweep.iterate(grid, finfo);
      Logging::setDoLog(false);
   }
}
#endif

#if false
TEST(StrategiesTest, SandBox)
{
   auto allStrategies = Strategies::getAllStrategies();
   Sweep sweep(std::move(allStrategies));
   CandidatesGrid grid;
   grid.setCandidates(Cell::rowCol2Field(0, 0), {1, 2});
   grid.setCandidates(Cell::rowCol2Field(0, 3), {1, 3});
   grid.setCandidates(Cell::rowCol2Field(0, 6), {2, 3});

   FieldsInfo finfo(grid);
   Logging::setDoLog(true);
   sweep.iterate(grid, finfo);
   std::cout << grid;
   Logging::setDoLog(false);
}
#endif
