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

 private:
   std::array<FieldBits, NumHouse> m_fieldsInHouse;
   std::array<FieldBits, NumField> m_visible;
};

} // namespace Sudoku
