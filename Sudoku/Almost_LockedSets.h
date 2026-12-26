#pragma once

#include "CandidatesGrid.h"
#include "GridTopology.h"
#include "Logging.h"
#include "MyAssert.h"
#include "SudokuDefines.h"
#include "SudokuUtils.h"

#include <boost/container/static_vector.hpp>
#include <vector>

namespace Sudoku
{

struct Almost_LockedSetsData
{
   const CandidatesGrid &grid;
   const std::vector<Field> &fields;
   const GridTopology &topology;
};

// N fields with N+0/1 values
template <Field F, Value EV> class Almost_LockedSet
{
 public:
   Almost_LockedSet(const CandidatesGrid &, Field);
   Almost_LockedSet(const CandidatesGrid &, std::span<const Field>);
   std::span<const Field> getFields() const;
   std::span<const Value> getValues() const;
   Value size() const;

   static constexpr Field MaxNumFields = F;
   static constexpr Value MaxNumValues = F + EV;

 private:
   boost::container::static_vector<Field, F> m_fields;
   boost::container::static_vector<Value, F + EV> m_values;
};

template <Field F, Value EV>
std::vector<Almost_LockedSet<F, EV>> Almost_LockedSet_Generate(const CandidatesGrid &, const GridTopology &);

template <Field F, Value EV>
void Almost_LockedSet_GenerateRecur(const Almost_LockedSetsData &data, std::vector<Almost_LockedSet<F, EV>> &alss,
                                    size_t first, const ValueBits values, const FieldBits visibility,
                                    std::array<Field, Almost_LockedSet<F, EV>::MaxNumFields> &fieldBuf, Field setSize);

// ************************* implementation *****************************

template <Field F, Value EV>
Almost_LockedSet<F, EV>::Almost_LockedSet(const CandidatesGrid &grid, std::span<const Field> fields)
{
   Utilities::MyAssert(fields.size() <= F);
   m_fields.insert(m_fields.end(), fields.begin(), fields.end());

   ValueBits valueBits;
   for (auto field : fields)
   {
      valueBits |= grid[field].getValues();
   }
   const auto numValues = valueBits.count();
   Utilities::MyAssert(numValues == fields.size() + EV, "Not an almost-locked set");
   m_values.resize(numValues);
   SudokuUtils::CopyValueBitsTo(valueBits, m_values.begin());
}

template <Field F, Value EV>
Almost_LockedSet<F, EV>::Almost_LockedSet(const CandidatesGrid &grid, Field field)
    : Almost_LockedSet<F, EV>(grid, std::span<Field>(&field, 1))
{
}

template <Field F, Value EV> Value Almost_LockedSet<F, EV>::Almost_LockedSet::size() const
{
   return m_fields.size();
}

template <Field F, Value EV> std::span<const Field> Almost_LockedSet<F, EV>::getFields() const
{
   return m_fields;
}

template <Field F, Value EV> std::span<const Value> Almost_LockedSet<F, EV>::getValues() const
{
   return m_values;
}

template <Field F, Value EV>
void Almost_LockedSet_GenerateRecur(const Almost_LockedSetsData &data, std::vector<Almost_LockedSet<F, EV>> &alss,
                                    size_t first, const ValueBits values, const FieldBits visibility,
                                    std::array<Field, Almost_LockedSet<F, EV>::MaxNumFields> &fieldBuf, Field setSize)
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
      if (static_cast<int>(commonValues.count()) == curSetSize + EV)
      {
         // Found an set, store it
         alss.emplace_back(data.grid, std::span<Field>(fieldBuf.begin(), fieldBuf.begin() + curSetSize));
      }
      // Look for larger sets?
      if (curSetSize < Almost_LockedSet<F, EV>::MaxNumFields)
      {
         Almost_LockedSet_GenerateRecur<F, EV>(data, alss, n + 1, commonValues, commonVisiblity, fieldBuf, curSetSize);
      }
   }
}

template <Field F, Value EV>
std::vector<Almost_LockedSet<F, EV>> Almost_LockedSet_Generate(const CandidatesGrid &grid, const GridTopology &topology)
{
   std::vector<Almost_LockedSet<F, EV>> result;
   std::vector<Field> fieldsActive;

   for (Field field : FieldAll)
   {
      const auto numCandidates = grid[field].size();
      if (numCandidates > 1 && numCandidates <= Almost_LockedSet<F, EV>::MaxNumValues)
      {
         fieldsActive.push_back(field);
      }
   }

   Almost_LockedSetsData data{grid, fieldsActive, topology};
   std::array<Field, Almost_LockedSet<F, EV>::MaxNumFields> fieldBuf;
   ValueBits valueBits;
   FieldBits visibility;
   visibility.flip(); // set all
   Almost_LockedSet_GenerateRecur<F, EV>(data, result, 0, valueBits, visibility, fieldBuf, 0);
   return result;
}

} // namespace Sudoku

template <Sudoku::Field F, Sudoku::Value EV>
std::ostream &operator<<(std::ostream &os, const Sudoku::Almost_LockedSet<F, EV> &set)
{
   os << Sudoku::Logging::ValuesToString(set.getValues());
   os << " => ";
   os << Sudoku::Logging::FieldsToString(set.getFields());
   return os;
}
