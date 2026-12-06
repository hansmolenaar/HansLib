#include <gtest/gtest.h>

#include "Single.h"
#include "SudokuDefines.h"
#include "Visibility.h"

using namespace Sudoku;
using namespace Utilities;

TEST(VisibilityTest, AreVisible)
{
   const Cell cell{42};
   ASSERT_TRUE(Visibility::areVisible(cell, Cell::getFromRowCol(4, 0)));
   ASSERT_TRUE(Visibility::areVisible(cell, Cell::getFromRowCol(0, 6)));
   ASSERT_TRUE(Visibility::areVisible(cell, Cell::getFromRowCol(3, 8)));
   ASSERT_FALSE(Visibility::areVisible(cell, Cell::getFromRowCol(8, 8)));
}

TEST(VisibilityTest, AreVisibleField)
{
   const Field field{0};
   ASSERT_TRUE(Visibility::areVisible(field, Cell::rowCol2Field(0, 3)));
   ASSERT_TRUE(Visibility::areVisible(field, Cell::rowCol2Field(8, 0)));
   ASSERT_TRUE(Visibility::areVisible(field, Cell::rowCol2Field(2, 2)));

   ASSERT_FALSE(Visibility::areVisible(field, Cell::rowCol2Field(3, 3)));
}

TEST(VisibilityTest, AreVisibleVia)
{
   const Cell cell{0};
   auto retval = Visibility::areVisibleVia(cell, cell);
   ASSERT_TRUE(retval.empty());

   retval = Visibility::areVisibleVia(cell, Cell::getFromRowCol(3, 3));
   ASSERT_TRUE(retval.empty());

   retval = Visibility::areVisibleVia(cell, Cell::getFromRowCol(0, 8));
   ASSERT_EQ(Single(retval), HouseType::Row);

   retval = Visibility::areVisibleVia(cell, Cell::getFromRowCol(8, 0));
   ASSERT_EQ(Single(retval), HouseType::Col);

   retval = Visibility::areVisibleVia(cell, Cell::getFromRowCol(2, 2));
   ASSERT_EQ(Single(retval), HouseType::Box);

   retval = Visibility::areVisibleVia(cell, Cell::getFromRowCol(0, 2));
   ASSERT_EQ(retval.size(), 2);
   ASSERT_EQ(retval[0], HouseType::Row);
   ASSERT_EQ(retval[1], HouseType::Box);

   retval = Visibility::areVisibleVia(cell, Cell::getFromRowCol(2, 0));
   ASSERT_EQ(retval.size(), 2);
   ASSERT_EQ(retval[0], HouseType::Col);
   ASSERT_EQ(retval[1], HouseType::Box);
}

TEST(VisibilityTest, AreVisibleViaLine)
{
   const Field field{Cell::rowCol2Field(0, 0)};
   auto retval = Visibility::areVisibleViaLine(field, field);
   ASSERT_FALSE(retval.has_value());

   retval = Visibility::areVisibleViaLine(field, Cell::rowCol2Field(0, 8));
   ASSERT_EQ(retval.value(), HouseType::Row);

   retval = Visibility::areVisibleViaLine(field, Cell::rowCol2Field(8, 0));
   ASSERT_EQ(retval.value(), HouseType::Col);

   retval = Visibility::areVisibleViaLine(field, Cell::rowCol2Field(8, 8));
   ASSERT_FALSE(retval.has_value());
}
