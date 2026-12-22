#include "AlmostLockedSets.h"
#include "CandidatesGrid.h"
#include "SudokuUtils.h"

#include <algorithm>

using namespace Sudoku;

AlmostLockedSets::AlmostLockedSets(const CandidatesGrid &grid)
{
   std::vector<Field> fieldLe4;

   for (Field field : FieldAll)
   {
      const auto numCandidates = grid[field].size();
      if (numCandidates <= 4)
      {
         fieldLe4.push_back(field);
      }
   }

   // Max size 3 als, cubic loop
   for (auto itr1 = fieldLe4.begin(); itr1 != fieldLe4.end(); ++itr1)
   {
      const auto bits1 = grid[*itr1].getValues();
      const auto common1 = bits1;
      if (common1.count() == 2)
      {
         const std::array<Field, 1> fields1{*itr1};
         m_sets.emplace_back(grid, fields1);
      }
      for (auto itr2 = itr1 + 1; itr2 != fieldLe4.end(); ++itr2)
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

            for (auto itr3 = itr2 + 1; itr3 != fieldLe4.end(); ++itr3)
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

   std::sort(m_sets.begin(), m_sets.end());
}
