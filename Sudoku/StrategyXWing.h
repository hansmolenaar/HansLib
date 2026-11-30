#pragma once

#include "House.h"
#include "IStrategy.h"
#include "OrderedFieldPair.h"
#include <optional>
#include <span>

namespace Sudoku
{
class LockedPair;

struct XWing
{
   Value value;
   OrderedFieldPair lockedPair0;
   House house0;
   OrderedFieldPair lockedPair1;
   House house1;
};

class StrategyXWing : public IStrategy
{
 public:
   void collect(const FieldsInfo &, FieldValues &) override;
   std::string getName() const override;

   static std::optional<XWing> isXWing(Value value, std::span<const OrderedFieldPair>);
};

} // namespace Sudoku
