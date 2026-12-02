#include <gtest/gtest.h>

#include "CandidatesGrid.h"
#include "House.h"
#include "IStrategy.h"
#include "Logging.h"
#include "StreamUtils.h"
#include "Sweep.h"
#include "TestModels.h"
#include "TestUtils.h"

using namespace Sudoku;

void TestUtils::CheckFieldValues(const CandidatesGrid &grid, const FieldValues &fieldsValues)
{
   for (auto fv : fieldsValues.get())
   {
      ASSERT_TRUE(grid[fv.field].contains(fv.value));
   }
}

void TestUtils::CheckFieldInfo(const FieldsInfo &finfoOld)
{
   const FieldsInfo finfo(finfoOld.getGrid());
   ASSERT_EQ(finfoOld.getActiveFields(), finfo.getActiveFields());
   ASSERT_EQ(finfoOld.getSolvedFields(), finfo.getSolvedFields());
   for (House h : House::getAllHouses())
   {
      ASSERT_EQ(finfoOld.getTopology().getHouseFields(h), finfo.getTopology().getHouseFields(h));
   }
   for (Value v : ValueAll)
   {
      ASSERT_EQ(finfoOld.getFieldsWithValue(v), finfo.getFieldsWithValue(v));
      ASSERT_EQ(finfoOld.getActiveFieldsWithValue(v), finfo.getActiveFieldsWithValue(v));
   }
}

void TestUtils::CheckStrategyInterface(Sudoku::IStrategy &strategy)
{
   const auto name = strategy.getName();
   // std::cout << "Check strategy name: " << name << "\n";
   ASSERT_FALSE(name.empty());

   // full grid
   const CandidatesGrid grid;
   FieldsInfo finfo(grid);
   FieldValues fieldValues;
   strategy.collect(finfo, fieldValues);
   ASSERT_EQ(fieldValues.size(), 0);

   // solved
   const auto solved = TestModels::getSolvedGrid();
   finfo = FieldsInfo(solved);
   fieldValues = strategy.collect(finfo);
   ASSERT_EQ(fieldValues.size(), 0);
}

void TestUtils::CheckStrategy(Sudoku::IStrategy &strategy, const Sudoku::CandidatesGrid &grid,
                              const Sudoku::GridChange &expect)
{
   Sweep sweep(&strategy);
   for (auto eqv : CandidatesGrid::getSymmetricEquivalents(grid))
   {
      FieldsInfo finfo(eqv);
      FieldValues fvs;

      strategy.collect(finfo, fvs);
      CheckFieldValues(eqv, fvs);
      EXPECT_EQ(fvs.size(), expect.numValuesChanged);
      auto numCandidates = finfo.getGrid().getNumCandidates();
      const auto changes = sweep.singleSweep(eqv, finfo);
      numCandidates -= finfo.getGrid().getNumCandidates();
      EXPECT_EQ(changes.numValuesChanged, numCandidates);
      EXPECT_EQ(changes.numValuesChanged, expect.numValuesChanged);
      ASSERT_EQ(changes.numFieldsSolved, expect.numFieldsSolved);
   }
}

void TestUtils::ShowStrategy(Sudoku::IStrategy &strategy, const Sudoku::CandidatesGrid &gridIn)
{
   CandidatesGrid grid = gridIn;
   FieldsInfo finfo(grid);
   Sweep sweep(&strategy);
   auto prv = grid;

   Logging::setDoLog(true);
   auto changes = sweep.singleSweep(grid, finfo);
   Logging::setDoLog(false);

   std::cout << prv << "\n" << grid << "\n" << CandidatesGrid::DifferenceToStrings(prv, grid);
   EXPECT_EQ(changes.numValuesChanged, 0);
   EXPECT_EQ(changes.numFieldsSolved, 0);
   ASSERT_TRUE(false);
}
