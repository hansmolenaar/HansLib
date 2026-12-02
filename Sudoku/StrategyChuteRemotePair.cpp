#include "StrategyChuteRemotePair.h"

#include "FieldsInfo.h"

using namespace Sudoku;

namespace
{
std::string GetName()
{
   return "Chute Remove Pair";
}
}; // namespace

void StrategyChuteRemotePair::collect(const FieldsInfo &finfo, FieldValues &fieldValues)
{
   // Loop over chutes
   //    any pair of bivalue cells in chute?
   //    Are they on different line-houses?
   //    Determine 'middle' cells -> cells in the chute that are not visible to the bivalue cells
   //    Do they contains exactly one of the bivalues?
   //    Remove that value from all cells visible to the bivalue cells in the chute
}

std::string StrategyChuteRemotePair::getName() const
{
   return GetName();
}
