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
   FieldBits getVisibleFields(Field) const;
   FieldBits getAllVisibleFields(const FieldBits &) const;
   FieldBits getChuteFields(ChuteType) const;

 private:
   std::array<FieldBits, NumHouse> m_fieldsInHouse;
   std::array<FieldBits, NumField> m_visible;
   std::array<FieldBits, NumChute> m_chutes;
};

} // namespace Sudoku
