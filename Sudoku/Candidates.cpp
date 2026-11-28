#include "Candidates.h"
#include "Contains.h"
#include "MyAssert.h"

#include <algorithm>
#include <ostream>
#include <string>

using namespace Sudoku;
using namespace Utilities;

namespace str = std::ranges;

bool Candidates::contains(Value v) const
{
   return Contains(m_candidates, v);
}

GridChange Candidates::removeCandidate(Value v)
{
   GridChange gridChange;
   const auto found = str::find(m_candidates, v);
   const bool anyChange = found != m_candidates.end();

   if (anyChange)
   {
      MyAssert(size() > 1, "Trying to remove solved value " + std::to_string(v));
      m_candidates.erase(found);
      gridChange.numValuesChanged = 1;
      if (isSolved())
      {
         gridChange.numFieldsSolved += 1;
      }
   }
   return gridChange;
}

bool Candidates::isSolved() const
{
   return size() == 1;
}

Index Candidates::size() const
{
   return m_candidates.size();
}

std::optional<Value> Candidates::tryGetSolvedValue() const
{
   if (m_candidates.size() != 1)
   {
      return {};
   }
   return m_candidates.front();
}

bool Candidates::setOnly(std::initializer_list<Value> values)
{
   const Field numCandidatesBefore = size();
   for (auto v : values)
   {
      Utilities::MyAssert(contains(v));
   }
   m_candidates = values;
   Utilities::MyAssert(!m_candidates.empty());
   str::sort(m_candidates);
   m_candidates.erase(std::unique(m_candidates.begin(), m_candidates.end()), m_candidates.end());
   return numCandidatesBefore != size();
   ;
}

std::array<std::string, NumBoxIndex> Candidates::ToStringsDifferences(const Candidates &candidates)
{
   std::array<std::string, NumBoxIndex> result;
   result[0] = "...";
   result[1] = "...";
   result[2] = "...";
   if (candidates.size() != NumValue)
   {
      for (Index idx : IndexAll)
      {
         const Value value = idx + 1;
         if (candidates.contains(value))
         {
            auto row = idx / NumBoxIndex;
            auto col = idx - row * NumBoxIndex;
            result[row][col] = char('0' + value);
         }
      }
   }
   return result;
}

std::array<std::string, NumBoxIndex> Candidates::ToStrings(const Candidates &candidates)
{
   std::array<std::string, NumBoxIndex> result;

   const auto solvedValue = candidates.tryGetSolvedValue();
   if (solvedValue)
   {
      result[0] = "   ";
      result[1] = "   ";
      result[2] = "   ";
      result[1][1] = char('0' + solvedValue.value());
   }
   else
   {
      result[0] = "...";
      result[1] = "...";
      result[2] = "...";
      for (Index idx : IndexAll)
      {
         const Value value = idx + 1;
         if (candidates.contains(value))
         {
            auto row = idx / NumBoxIndex;
            auto col = idx - row * NumBoxIndex;
            result[row][col] = char('0' + value);
         }
      }
   }
   return result;
}

bool Candidates::contains(std::span<const Value> values) const
{
   return str::all_of(values, [this](Value value) { return contains(value); });
}

ValueBits Candidates::getValues() const
{
   ValueBits result;
   for (Value value : m_candidates)
   {
      result.set(value);
   }
   return result;
}

std::ostream &operator<<(std::ostream &os, const Sudoku::Candidates &candidates)
{
   os << "Candidates (";
   for (Value value : ValueAll)
   {
      if (candidates.contains(value))
      {
         os << std::to_string(value) << " ";
      }
   }
   os << ")";
   return os;
}

std::optional<OrderedValuePair> Candidates::isOrderedValuePair() const
{
   if (m_candidates.size() == 2)
   {
      return OrderedValuePair{m_candidates[0], m_candidates[1]};
   }
   return {};
}
