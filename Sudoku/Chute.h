#pragma once

#include "SudokuDefines.h"

namespace Sudoku
{

namespace Chute
{
std::array<FieldBits, NumChute> getFields();
};

} // namespace Sudoku

// std::ostream &operator<<(std::ostream &, const Sudoku::ChuteType &);
