#include "Chute.h"
#include "Cell.h"
#include "SudokuDefines.h"

using namespace Sudoku;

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
