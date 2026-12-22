#pragma once

#include "BitsetUtils.h"
#include "Cell.h"
#include "MyAssert.h"
#include "SudokuDefines.h"

#include <algorithm>
#include <boost/container/static_vector.hpp>
#include <iterator>
#include <optional>
#include <ranges>
#include <vector>

namespace Sudoku
{

class CandidatesGrid;

namespace SudokuUtils
{
ValueBits getUniqueActiveValuesInCells(const CandidatesGrid &, const FieldBits &);

FieldBits getFields(std::span<const Cell>);
FieldBits getFields(std::span<const Field>);

Field FirstField(const FieldBits &);

inline auto FieldBitsToRange(const FieldBits &fb)
{
   return FieldAll | std::views::filter(Utilities::Bitset{fb});
}

inline auto ValueBitsToRange(const ValueBits &vb)
{
   return ValueAll | std::views::filter(Utilities::Bitset{vb});
}

template <class OutputIt> inline OutputIt CopyFieldBitsTo(const FieldBits &fb, OutputIt d_first)
{
   for (Field field : FieldAll)
   {
      if (fb.test(field))
      {
         *d_first = field;
         ++d_first;
      }
   }
   return d_first;
}

template <class OutputIt> inline OutputIt CopyValueBitsTo(const ValueBits &fb, OutputIt d_first)
{
   for (Value value : ValueAll)
   {
      if (fb.test(value))
      {
         *d_first = value;
         ++d_first;
      }
   }
   return d_first;
}

// Convenience function for testing
inline std::vector<Field> FieldBitsToVector(const FieldBits &fb)
{
   std::vector<Field> result;
   CopyFieldBitsTo(fb, std::back_inserter(result));
   return result;
}

inline Field SingleField(const FieldBits &fb)
{
   std::optional<Field> result;
   for (Field field : FieldBitsToRange(fb))
   {
      Utilities::MyAssert(!result.has_value(), "Single: more than 1 field bit set");
      result = field;
   }
   Utilities::MyAssert(result.has_value(), "Single: no field bits set");
   return result.value();
}

} // namespace SudokuUtils
} // namespace Sudoku
