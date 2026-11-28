#pragma once

#include "Network.h"
#include "SudokuDefines.h"

namespace Sudoku
{
class BilocationFields;

class StrongLinkNetworks
{
 public:
   StrongLinkNetworks(const BilocationFields &, Value);
   const std::vector<Network> &get() const;

 private:
   std::vector<Network> m_networks;
};

} // namespace Sudoku

// std::ostream &operator<<(std::ostream &, const Sudoku::BilocationFields &);
