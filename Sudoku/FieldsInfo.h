#pragma once

#include "BilocationFields.h"
#include "BivalueFields.h"
#include "CandidatesGrid.h"
#include "GridTopology.h"
#include "SudokuDefines.h"
#include "SudokuUtils.h"

namespace Sudoku
{

struct House;

class FieldsInfo
{
 public:
   explicit FieldsInfo(const CandidatesGrid &grid);
   void update();
   const CandidatesGrid &getGrid() const;
   const GridTopology &getTopology() const;
   FieldBits getHouseFields(const House &) const;

   FieldBits getFieldsWithValue(Value) const;
   FieldBits getActiveFieldsWithValue(Value) const;
   FieldBits getActiveFields() const;
   FieldBits getSolvedFields() const;
   FieldBits getVisibleFields(Field) const;
   FieldBits getAllVisibleFields(const FieldBits &) const;

   const BilocationFields &getBilocationFields() const;
   const BivalueFields &getBivalueFields() const;

   template <class OutputIt> static void BitsToFields(const FieldBits &fb, OutputIt itr);

 private:
   // Immutable
   GridTopology m_topology;

   const CandidatesGrid *m_grid;

   // Mutable
   std::array<FieldBits, NumValue + 1> m_activeFieldswithValue;
   std::array<FieldBits, NumValue + 1> m_fieldswithValue;
   FieldBits m_activeFields;
   FieldBits m_solvedFields;
   BilocationFields m_bilocationFields;
   BivalueFields m_bivalueFields;
};

template <class OutputIt> void FieldsInfo::BitsToFields(const FieldBits &fb, OutputIt itr)
{
   for (Field field : FieldAll)
   {
      if (fb[field])
      {
         *itr = field;
         ++itr;
      }
   }
}

} // namespace Sudoku
