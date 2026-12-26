#pragma once

#include "Almost_LockedSets.h"

namespace Sudoku
{
class CandidatesGrid;
class GridTopology;

constexpr Field AlmostLockSetMaxNumFields = 3;

using AlmostLockedSet = Almost_LockedSet<AlmostLockSetMaxNumFields, 1>;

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
