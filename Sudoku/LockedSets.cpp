#include "LockedSets.h"
#include "Almost_LockedSets.h"
#include "CandidatesGrid.h"
#include "GridTopology.h"
#include "SudokuUtils.h"
#include <ostream>

using namespace Sudoku;

LockedSets::LockedSets(const CandidatesGrid &grid, const GridTopology &topology)
    : m_sets(Almost_LockedSet_Generate<LockSetMaxNumFields, 0>(grid, topology))
{
}

std::span<const LockedSet> LockedSets::get() const
{
   return m_sets;
}

std::ostream &operator<<(std::ostream &os, const Sudoku::LockedSets &lss)
{
   os << "Locked Sets:\n";
   for (const auto &ls : lss.get())
   {
      os << ls << "\n";
   }
   return os;
}
