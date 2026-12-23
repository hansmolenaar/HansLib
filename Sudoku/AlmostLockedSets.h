#pragma once

#include "AlmostLockedSet.h"

#include <vector>

namespace Sudoku
{
class CandidatesGrid;

// N fields with N+1 values
class AlmostLockedSets
{
 public:
   explicit AlmostLockedSets(const CandidatesGrid &);
   std::span<const AlmostLockedSet> get() const;

   static constexpr Value maxSize = 3;

 private:
   std::vector<AlmostLockedSet> m_sets;
};

} // namespace Sudoku

std::ostream &operator<<(std::ostream &, const Sudoku::AlmostLockedSets &);
