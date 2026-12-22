#include <algorithm>
#include <gtest/gtest.h>

#include "CandidatesGrid.h"
#include "FieldsInfo.h"
#include "House.h"
#include "SudokuDefines.h"
#include "SudokuUtils.h"

#include <algorithm>
#include <iterator>

using namespace Sudoku;
using namespace Utilities;

namespace str = std::ranges;

TEST(SudokuUtilsTest, Basic)
{
   CandidatesGrid grid;
   grid.setGiven(1, 1);
   grid.setGiven(2, 2);
   FieldBits someCells;
   someCells.set(0);
   someCells.set(2);

   auto retval = SudokuUtils::getUniqueActiveValuesInCells(grid, someCells);
   ASSERT_EQ(retval.count(), 8);

   FieldsInfo finfo(grid);
   grid.update(finfo);
   retval = SudokuUtils::getUniqueActiveValuesInCells(grid, someCells);
   ASSERT_EQ(retval.count(), 7);

   someCells.reset();
   someCells.set(1);
   someCells.set(2);
   retval = SudokuUtils::getUniqueActiveValuesInCells(grid, someCells);
   ASSERT_EQ(retval.count(), 0);

   someCells.reset();
   someCells.set(0);
   someCells.set(4);
   retval = SudokuUtils::getUniqueActiveValuesInCells(grid, someCells);
   ASSERT_EQ(retval.count(), 7);
}

TEST(SudokuUtilsTest, GetActiveCandidatesInCells)
{
   CandidatesGrid cg;
   FieldsInfo finfo(cg);
   const House house(HouseType::Row, 0);
   const auto houseFields = finfo.getTopology().getHouseFields(house);
   auto retval = SudokuUtils::getUniqueActiveValuesInCells(cg, houseFields);
   ASSERT_EQ(retval.count(), NumCellsInHouse);

   cg.removeCandidate(0, 9);
   finfo.update();
   retval = SudokuUtils::getUniqueActiveValuesInCells(cg, houseFields);
   ASSERT_EQ(retval.count(), NumCellsInHouse);

   cg.setGiven(1, 5);
   finfo.update();
   retval = SudokuUtils::getUniqueActiveValuesInCells(cg, houseFields);
   ASSERT_EQ(retval.count(), NumCellsInHouse - 1);
}

TEST(SudokuUtilsTest, CopyValueBitsTo)
{
   ValueBits bits;
   std::vector<Value> values;
   SudokuUtils::CopyValueBitsTo(bits, std::back_inserter(values));
   ASSERT_TRUE(values.empty());

   bits.set(1);
   values.clear();
   SudokuUtils::CopyValueBitsTo(bits, std::back_inserter(values));
   ASSERT_TRUE(str::equal(values, std::vector<Value>{1}));

   bits.set(9);
   values.clear();
   SudokuUtils::CopyValueBitsTo(bits, std::back_inserter(values));
   ASSERT_TRUE(str::equal(values, std::vector<Value>{1, 9}));
}
