#pragma once

#include "Network.h"
#include "SudokuDefines.h"

namespace Sudoku
{
class BilocationFields;
class BivalueFields;
class CandidatesGrid;
class FieldsInfo;

class StrongLinkNetworks
{
 public:
   StrongLinkNetworks(const FieldsInfo &, Value);
   StrongLinkNetworks(const CandidatesGrid &grid, const BilocationFields &, const BivalueFields &, Value);
   const std::vector<Network> &get() const;

 private:
   std::vector<Network> m_networks;
};

} // namespace Sudoku

// std::ostream &operator<<(std::ostream &, const Sudoku::BilocationFields &);
