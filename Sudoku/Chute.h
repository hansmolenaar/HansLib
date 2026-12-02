#pragma once

#include "House.h"
#include "SudokuDefines.h"

namespace Sudoku
{

namespace Chute
{
std::array<FieldBits, NumChute> getFields();
House toLineHouse(ChuteType, Field);
}; // namespace Chute

} // namespace Sudoku

// std::ostream &operator<<(std::ostream &, const Sudoku::ChuteType &);
