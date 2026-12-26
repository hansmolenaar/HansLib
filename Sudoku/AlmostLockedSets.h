#pragma once

#include "Almost_LockedSets.h"

namespace Sudoku
{
class CandidatesGrid;
class GridTopology;

using AlmostLockedSet = Almost_LockedSet<3, 1>;

// N fields with N+1 values
class AlmostLockedSets
{
 public:
   AlmostLockedSets(const CandidatesGrid &, const GridTopology &);
   std::span<const AlmostLockedSet> get() const;

 private:
   std::vector<AlmostLockedSet> m_sets;
};

} // namespace Sudoku

std::ostream &operator<<(std::ostream &, const Sudoku::AlmostLockedSets &);
