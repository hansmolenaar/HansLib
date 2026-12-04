#pragma once

#include "SudokuDefines.h"

namespace Sudoku
{

struct House;

class GridTopology
{
 public:
   GridTopology();
   FieldBits getHouseFields(const House &) const;
   FieldBits getChuteFields(ChuteType) const;

   // Does include self
   FieldBits getBoxFields(Field) const;

   FieldBits getVisibleFields(Field, bool = false) const;
   FieldBits getAllVisibleFields(const FieldBits &) const;

 private:
   std::array<FieldBits, NumHouse> m_fieldsInHouse;
   std::array<FieldBits, NumField> m_visible;
   std::array<FieldBits, NumChute> m_chutes;
   std::array<FieldBits, NumCellsInHouse> m_boxes;
};

} // namespace Sudoku
