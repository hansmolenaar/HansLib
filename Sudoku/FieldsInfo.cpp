
#include "FieldsInfo.h"
#include "House.h"
#include "SudokuDefines.h"

using namespace Sudoku;
using namespace Utilities;

namespace
{
} // namespace

FieldsInfo::FieldsInfo(const CandidatesGrid &grid)
    : m_grid(&grid), m_bilocationFields(grid, m_topology), m_bivalueFields(grid)
{
   update();
}

void FieldsInfo::update()
{
   // Clear all mutable data and ...
   m_solvedFields.reset();
   m_activeFields.reset();
   for (Value value : ValueAll)
   {
      m_activeFieldswithValue[value].reset();
      m_fieldswithValue[value].reset();
   }

   // ... refill
   for (Field field : FieldAll)
   {
      const Candidates &candidates = (*m_grid)[field];
      if (candidates.isSolved())
      {
         m_solvedFields.set(field);
      }
      else
      {
         m_activeFields.set(field);
         for (Value value : candidates)
         {
            m_activeFieldswithValue[value].set(field);
         }
      }

      for (Value value : candidates)
      {
         m_fieldswithValue[value].set(field);
      }
   }

   m_bilocationFields = BilocationFields(*m_grid, m_topology);
   m_bivalueFields = BivalueFields(*m_grid);
}

FieldBits FieldsInfo::getVisibleFields(Field field) const
{
   return m_topology.getVisibleFields(field);
}

FieldBits FieldsInfo::getAllVisibleFields(const FieldBits &fieldBits) const
{
   return m_topology.getAllVisibleFields(fieldBits);
}

FieldBits FieldsInfo::getHouseFields(const House &house) const
{
   return m_topology.getHouseFields(house);
}

FieldBits FieldsInfo::getActiveFieldsWithValue(Value value) const
{
   return m_activeFieldswithValue.at(value);
}

FieldBits FieldsInfo::getActiveFields() const
{
   return m_activeFields;
}

FieldBits FieldsInfo::getSolvedFields() const
{
   return m_solvedFields;
}

FieldBits FieldsInfo::getFieldsWithValue(Value value) const
{
   return m_fieldswithValue.at(value);
}

const CandidatesGrid &FieldsInfo::getGrid() const
{
   return *m_grid;
}

const GridTopology &FieldsInfo::getTopology() const
{
   return m_topology;
}

const BilocationFields &FieldsInfo::getBilocationFields() const
{
   return m_bilocationFields;
}

const BivalueFields &FieldsInfo::getBivalueFields() const
{
   return m_bivalueFields;
}
