#pragma once

#include "IStrategy.h"

namespace Sudoku
{

class StrategyRectangleElimination : public IStrategy
{
 public:
   void collect(const FieldsInfo &, FieldValues &) override;
   std::string getName() const override;
};

} // namespace Sudoku
