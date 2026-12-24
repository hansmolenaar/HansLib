#include "LockedSets.h"
#include "CandidatesGrid.h"
#include "GridTopology.h"
#include "SudokuUtils.h"
#include <ostream>

using namespace Sudoku;

namespace
{
struct LsGenerateData
{
   const CandidatesGrid &grid;
   const std::vector<Field> &fields;
   const GridTopology &topology;
};

void LsGenerateRecuct(const LsGenerateData &data, std::vector<LockedSet> &lss, size_t first, const ValueBits values,
                      const FieldBits visibility, std::array<Field, LockedSet::MaxNumField> &fieldBuf, Field setSize)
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
      if (static_cast<int>(commonValues.count()) == curSetSize)
      {
         // Found an Locked Set, store it
         lss.emplace_back(data.grid, std::span<Field>(fieldBuf.begin(), fieldBuf.begin() + curSetSize));
      }
      // Look for larger sets?
      if (curSetSize < LockedSet::MaxNumField)
      {
         LsGenerateRecuct(data, lss, n + 1, commonValues, commonVisiblity, fieldBuf, curSetSize);
      }
   }
}
} // namespace

LockedSets::LockedSets(const CandidatesGrid &grid, const GridTopology &topology)
{
   std::vector<Field> fieldsActive;

   for (Field field : FieldAll)
   {
      const auto numCandidates = grid[field].size();
      if (numCandidates > 1 && numCandidates <= LockedSet::MaxNumValues)
      {
         fieldsActive.push_back(field);
      }
   }

   LsGenerateData data{grid, fieldsActive, topology};
   std::array<Field, LockedSet::MaxNumField> fieldBuf;
   ValueBits valueBits;
   FieldBits visibility;
   visibility.flip(); // set all
   LsGenerateRecuct(data, m_sets, 0, valueBits, visibility, fieldBuf, 0);
}

std::span<const LockedSet> LockedSets::get() const
{
   return m_sets;
}

std::ostream &operator<<(std::ostream &os, const Sudoku::LockedSets &lss)
{
   for (const auto &ls : lss.get())
   {
      os << ls << "\n";
   }
   return os;
}
