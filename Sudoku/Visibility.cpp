#include "Visibility.h"
#include "SudokuDefines.h"

using namespace Sudoku;

bool Visibility::areVisible(const Cell &cell0, const Cell &cell1)
{
   if (cell0.field == cell1.field)
   {
      return false;
   }
   return (cell0.row == cell1.row || cell0.col == cell1.col || cell0.box == cell1.box);
} // namespace std::ranges

bool Visibility::areVisible(Field field0, Field field1)
{
   return areVisible(Cell::get(field0), Cell::get(field1));
}

boost::container::static_vector<HouseType, 2> Visibility::areVisibleVia(const Cell &cell0, const Cell &cell1)
{
   if (cell0.field == cell1.field)
      return {};
   boost::container::static_vector<HouseType, 2> result;
   for (HouseType type : HouseTypeAll)
   {
      if (cell0[type] == cell1[type])
      {
         result.push_back(type);
      }
   }
   return result;
}

std::optional<HouseType> Visibility::areVisibleViaLine(Field field1, Field field2)
{
   if (field1 == field2)
   {
      return {};
   }
   const Cell cell1 = Cell::get(field1);
   const Cell cell2 = Cell::get(field2);
   if (cell1.row == cell2.row)
   {
      return HouseType::Row;
   }
   else if (cell1.col == cell2.col)
   {
      return HouseType::Col;
   }
   else
   {
      return {};
   }
}
