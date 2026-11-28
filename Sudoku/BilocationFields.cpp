#include "BilocationFields.h"
#include "Candidates.h"
#include "CandidatesGrid.h"
#include "GridTopology.h"
#include "House.h"
#include "MyAssert.h"
#include "SudokuUtils.h"
#include "UniqueSorted.h"

#include <algorithm>
#include <array>

using namespace Sudoku;
using namespace Utilities;

namespace str = std::ranges;

BilocationFields::BilocationFields(const CandidatesGrid &grid, const GridTopology &topology)
{
   std::array<FieldBits, NumValue + 1> fieldsWithValue;

   for (Field field : FieldAll)
   {
      if (grid[field].isSolved())
      {
         continue;
      }
      for (auto itrValue = grid[field].cbegin(); itrValue != grid[field].cend(); ++itrValue)
      {
         fieldsWithValue[*itrValue].set(field);
      }
   }

   for (Value value : ValueAll)
   {
      for (const House &house : House::getAllHouses())
      {
         const auto houseBits = topology.getHouseFields(house);
         const auto fieldBits = houseBits & fieldsWithValue[value];

         if (fieldBits.count() == 2)
         {
            size_t pos = 0;
            std::array<Field, 2> fieldPair;
            for (Field field : SudokuUtils::FieldBitsToRange(fieldBits))
            {
               MyAssert(pos < 2);
               fieldPair[pos] = field;
               ++pos;
            }
            m_fields[value].emplace_back(fieldPair[0], fieldPair[1]);
         }
      }

      // Remove multiples
      UniqueSorted(m_fields[value]);
   }
}

const std::vector<OrderedFieldPair> &BilocationFields::get(Value value) const
{
   return m_fields.at(value);
}

std::vector<Link> BilocationFields::getLinks(Value value) const
{
   std::vector<Link> links(m_fields.at(value).size());
   str::transform(m_fields.at(value), links.begin(), [](const auto &blf) { return Link{blf, LinkType::Strong}; });
   return links;
}
