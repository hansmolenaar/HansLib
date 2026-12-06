#pragma once

#include "House.h"
#include "IStrategy.h"

namespace Sudoku
{

class Network;
class GridTopology;

struct RectangleElimination
{
   Value value = ValueUndefined;

   Field wing1 = FieldUndefined;
   Field hinge = FieldUndefined;
   Field wing2 = FieldUndefined;

   House line1;
   House line2;
};

HouseType OtherHouseLineType(HouseType);

class StrategyRectangleElimination : public IStrategy
{
 public:
   void collect(const FieldsInfo &, FieldValues &) override;
   std::string getName() const override;

   static void collectFromNetwork(const FieldsInfo &, Value, const Network &, FieldValues &);
   static std::optional<RectangleElimination> analyzeBox(Value, Field, FieldBits);
   static std::optional<RectangleElimination> findHinge(const RectangleElimination &, const Network &,
                                                        const FieldsInfo &);
};

} // namespace Sudoku
