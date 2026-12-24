#include "AlmostLockedSets.h"
#include "CandidatesGrid.h"
#include "SudokuUtils.h"
#include <ostream>

using namespace Sudoku;

namespace
{
struct AlsGenerateData
{
   const CandidatesGrid &grid;
   const std::vector<Field> &fields;
};

void AlsGenerateRecuct(const AlsGenerateData &data, std::vector<AlmostLockedSet> &alss, size_t first,
                       const ValueBits values, Field *fieldBuf, Field setSize)
{
   const Field curSetSize = setSize + 1;
   for (size_t n = first; n < data.fields.size(); ++n)
   {
      const Field field = data.fields.at(n);
      const auto fieldValues = data.grid[field].getValues();
      const ValueBits common = values | fieldValues;
      fieldBuf[setSize] = field;
      if (static_cast<int>(common.count()) == curSetSize + 1)
      {
         // Found an ALS, store it
         alss.emplace_back(data.grid, std::span<Field>(fieldBuf, fieldBuf + curSetSize));
      }
      // Look for larger sets?
      if (curSetSize < AlmostLockedSet::MaxNumField)
      {
         AlsGenerateRecuct(data, alss, n + 1, common, fieldBuf, curSetSize);
      }
   }
}
} // namespace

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

   AlsGenerateData data{grid, fieldsActive};
   std::array<Field, AlmostLockedSet::MaxNumField> fieldBuf;
   Field *fieldBufPtr = fieldBuf.data();
   ValueBits valueBits;
   AlsGenerateRecuct(data, m_sets, 0, valueBits, fieldBufPtr, 0);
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
