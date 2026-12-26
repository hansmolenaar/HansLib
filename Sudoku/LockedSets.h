#pragma once

#include "Almost_LockedSets.h"

namespace Sudoku
{
class CandidatesGrid;
class GridTopology;

// N fields with N values
constexpr Field LockSetMaxNumFields = 4;
using LockedSet = Almost_LockedSet<LockSetMaxNumFields, 0>;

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
