#include "Chute.h"
#include "Cell.h"
#include "MyAssert.h"
#include "SudokuDefines.h"
#include <utility>

using namespace Sudoku;
using namespace Utilities;

std::array<FieldBits, NumChute> Chute::getFields()
{
   std::array<FieldBits, NumChute> result;
   for (Field field : FieldAll)
   {
      const auto cell = Cell::get(field);
      const auto hori = cell.row / 3;
      const auto vert = cell.col / 3;
      result[0 + hori].set(field);
      result[3 + vert].set(field);
   }
   return result;
}

House Chute::toLineHouse(ChuteType chuteType, Field field)
{
   const Cell cell = Cell::get(field);
   const auto chuteIndex = std::to_underlying(chuteType);
   if (chuteType < ChuteType::Vertical0)
   {
      const auto hori = cell.row / 3;
      MyAssert(chuteIndex == hori);
      return House{HouseType::Row, cell.row};
   }
   else
   {
      const auto vert = cell.col / 3;
      MyAssert(chuteIndex == vert + 3);
      return House{HouseType::Col, cell.col};
   }
}
