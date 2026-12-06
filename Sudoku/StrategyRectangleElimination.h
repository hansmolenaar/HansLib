#pragma once

#include "House.h"
#include "IStrategy.h"

namespace Sudoku
{

class Network;

struct RectangleElimination
{
   Field wing1 = FieldUndefined;
   Field hinge = FieldUndefined;
   Field wing2 = FieldUndefined;

   House line1;
   House line2;
};

class StrategyRectangleElimination : public IStrategy
{
 public:
   void collect(const FieldsInfo &, FieldValues &) override;
   std::string getName() const override;

   static void collectFromNetwork(const FieldsInfo &, Value, const Network &, FieldValues &);
   static std::optional<RectangleElimination> analyzeBox(Field, FieldBits);
};

} // namespace Sudoku
