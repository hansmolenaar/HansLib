#include "AlmostLockedSets.h"
#include "CandidatesGrid.h"
#include "GridTopology.h"
#include "SudokuUtils.h"
#include <ostream>

using namespace Sudoku;

namespace
{
struct AlsGenerateData
{
   const CandidatesGrid &grid;
   const std::vector<Field> &fields;
   const GridTopology &topology;
};

void AlsGenerateRecuct(const AlsGenerateData &data, std::vector<AlmostLockedSet> &alss, size_t first,
                       const ValueBits values, const FieldBits visibility,
                       std::array<Field, AlmostLockedSet::MaxNumField> &fieldBuf, Field setSize)
{
   const Field curSetSize = setSize + 1;
   for (size_t n = first; n < data.fields.size(); ++n)
   {
      const Field field = data.fields.at(n);
      if (!visibility.test(field))
      {
         continue;
      }
      const auto fieldValues = data.grid[field].getValues();
      const ValueBits commonValues = values | fieldValues;
      const FieldBits commonVisiblity = visibility & data.topology.getVisibleFields(field, true);
      fieldBuf[setSize] = field;
      if (static_cast<int>(commonValues.count()) == curSetSize + 1)
      {
         // Found an ALS, store it
         alss.emplace_back(data.grid, std::span<Field>(fieldBuf.begin(), fieldBuf.begin() + curSetSize));
      }
      // Look for larger sets?
      if (curSetSize < AlmostLockedSet::MaxNumField)
      {
         AlsGenerateRecuct(data, alss, n + 1, commonValues, commonVisiblity, fieldBuf, curSetSize);
      }
   }
}
} // namespace

AlmostLockedSets::AlmostLockedSets(const CandidatesGrid &grid, const GridTopology &topology)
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

   AlsGenerateData data{grid, fieldsActive, topology};
   std::array<Field, AlmostLockedSet::MaxNumField> fieldBuf;
   ValueBits valueBits;
   FieldBits visibility;
   visibility.flip(); // set all
   AlsGenerateRecuct(data, m_sets, 0, valueBits, visibility, fieldBuf, 0);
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
