#include "AlmostLockedSets.h"
#include "CandidatesGrid.h"
#include "SudokuUtils.h"
#include <ostream>

using namespace Sudoku;

AlmostLockedSets::AlmostLockedSets(const CandidatesGrid &grid)
{
   std::vector<Field> fieldsActive;

   for (Field field : FieldAll)
   {
      const auto numCandidates = grid[field].size();
      if (numCandidates > 1 && numCandidates <= AlmostLockedSet::MaxNumValues)
      {
         fieldsActive.push_back(field);
      }
   }

   // Max size 3 als, cubic loop
   for (auto itr1 = fieldsActive.begin(); itr1 != fieldsActive.end(); ++itr1)
   {
      const auto bits1 = grid[*itr1].getValues();
      const auto common1 = bits1;
      if (common1.count() == 2)
      {
         const std::array<Field, 1> fields1{*itr1};
         m_sets.emplace_back(grid, fields1);
      }
      for (auto itr2 = itr1 + 1; itr2 != fieldsActive.end(); ++itr2)
      {
         const auto bits2 = grid[*itr2].getValues();
         const auto common12 = bits1 | bits2;
         if (common12.count() <= 4)
         {
            if (common12.count() == 3)
            {
               const std::array<Field, 2> fields2{*itr1, *itr2};
               m_sets.emplace_back(grid, fields2);
            }

            for (auto itr3 = itr2 + 1; itr3 != fieldsActive.end(); ++itr3)
            {
               const auto bits3 = grid[*itr3].getValues();
               const auto common123 = common12 | bits3;
               if (common123.count() == 4)
               {
                  const std::array<Field, 3> fields3{*itr1, *itr2, *itr3};
                  m_sets.emplace_back(grid, fields3);
               }
            }
         }
      }
   }
}

std::span<const AlmostLockedSet> AlmostLockedSets::get() const
{
   return m_sets;
}

std::ostream &operator<<(std::ostream &os, const Sudoku::AlmostLockedSets &alss)
{
   for (const auto &als : alss.get())
   {
      os << als << "\n";
   }
   return os;
}
