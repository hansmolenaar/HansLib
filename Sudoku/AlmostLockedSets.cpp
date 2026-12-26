#include "AlmostLockedSets.h"
#include <ostream>

using namespace Sudoku;

AlmostLockedSets::AlmostLockedSets(const CandidatesGrid &grid, const GridTopology &topology)
    : m_sets(Almost_LockedSet_Generate<AlmostLockSetMaxNumFields, 1>(grid, topology))
{
}

std::span<const AlmostLockedSet> AlmostLockedSets::get() const
{
   return m_sets;
}

std::ostream &operator<<(std::ostream &os, const Sudoku::AlmostLockedSets &alss)
{
   os << "Almost Locked Sets:\n";
   for (const auto &als : alss.get())
   {
      os << als << "\n";
   }
   return os;
}
