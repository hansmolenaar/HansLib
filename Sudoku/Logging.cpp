#include "Logging.h"
#include "BitsetUtils.h"
#include "SudokuUtils.h"

#include <iterator>
#include <ostream>
#include <string>

using namespace Sudoku;

namespace
{
static bool s_doLog = false;
}
void Logging::setDoLog(bool onOff)
{
   s_doLog = onOff;
}

bool Logging::getDoLog()
{
   return s_doLog;
}

std::ostream &operator<<(std::ostream &os, const Sudoku::Logging &logging)
{
   os << logging.strategyName << ": " << logging.info.str() << " -> ";
   os << logging.numChanges << " candidate" << (logging.numChanges == 1 ? "" : "s") << " removed\n";
   return os;
}

std::ostream &operator<<(std::ostream &os, const Sudoku::ValueBits &valueBits)
{
   std::vector<Value> values;
   SudokuUtils::CopyValueBitsTo(valueBits, std::back_inserter(values));
   os << Logging::ValuesToString(values);
   return os;
}

std::string Logging::FieldsToString(std::span<const Field> fields)
{
   std::string os = "(";
   bool first = true;
   for (Field field : fields)
   {
      os += (first ? "" : " ");
      first = false;
      os += Cell::ToString(Cell::get(field));
   }
   os += ")";

   return os;
}

std::ostream &operator<<(std::ostream &os, const FieldBits &fieldBits)
{
   os << SudokuUtils::FieldBitsToVector(fieldBits);
   return os;
}

std::string Logging::ValuesToString(std::span<const Value> values)
{
   std::string result;
   result += "{";
   bool first = true;
   for (Value value : values)
   {
      result += (first ? "" : " ");
      result += std::to_string(value);
      first = false;
   }
   result += "}";
   return result;
}

std::ostream &operator<<(std::ostream &os, std::span<const Sudoku::Field> fields)
{
   const FieldBits fieldBits = Utilities::Bitset<FieldBits().size()>::create(fields);
   os << fieldBits;
   return os;
}
