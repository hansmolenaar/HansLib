#include "LockedPairs.h"
#include "BilocationFields.h"
#include "House.h"
#include "SudokuUtils.h"
#include "UniqueSorted.h"
#include <algorithm>
#include <ostream>
#include <stdexcept>

using namespace Sudoku;
using namespace Utilities;

// Locked Pair

LockedPair::LockedPair(Value value, Field cell0, Field cell1) : m_value(value), m_fields{cell0, cell1}
{
}

Value LockedPair::getValue() const
{
   return m_value;
}

Field LockedPair::operator[](int pos) const
{
   if (pos == 0)
   {
      return m_fields.fieldMin;
   }
   else if (pos == 1)
   {
      return m_fields.fieldMax;
   }
   throw std::runtime_error("Lockedpair invalid indes");
}

OrderedFieldPair LockedPair::getCells() const
{
   return m_fields;
}

std::ostream &operator<<(std::ostream &os, const Sudoku::LockedPair &lp)
{
   os << Cell::get(lp[0]) << " <=> " << Cell::get(lp[1]) << " (v" << lp.getValue() << ")";
   return os;
}

// Locked Pairs

LockedPairs::LockedPairs(const FieldsInfo &finfo)
{
   const BilocationFields blf(finfo.getGrid(), finfo.getTopology());
   for (Value value : ValueAll)
   {
      const auto links = blf.getLinks(value);
      for (const auto link : links)
      {
         m_lockedPairs[value].emplace_back(value, link.cellMin.field, link.cellMax.field);
      }
   }

   // Remove duplicates
   for (Value value : ValueAll)
   {
      UniqueSorted(m_lockedPairs.at(value));
   }
}
std::span<const LockedPair> LockedPairs::getPairs(Value value) const
{
   return m_lockedPairs.at(value);
}

std::ostream &operator<<(std::ostream &os, const Sudoku::LockedPairs &lps)
{
   os << "Locked Pairs\n\n";
   for (Value value : ValueAll)
   {
      const auto &pairs = lps.getPairs(value);
      for (const auto &lp : pairs)
      {
         os << value << " :  " << lp << "\n";
      }
   }
   return os;
}
