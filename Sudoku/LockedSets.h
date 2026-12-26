#pragma once

#include "Almost_LockedSets.h"

namespace Sudoku
{
class CandidatesGrid;
class GridTopology;

using LockedSet = Almost_LockedSet<4, 0>;

// N fields with N+1 values
class LockedSets
{
 public:
   LockedSets(const CandidatesGrid &, const GridTopology &);
   std::span<const LockedSet> get() const;

 private:
   std::vector<LockedSet> m_sets;
};

} // namespace Sudoku

std::ostream &operator<<(std::ostream &, const Sudoku::LockedSets &);
