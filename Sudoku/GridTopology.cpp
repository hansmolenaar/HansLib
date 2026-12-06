#include "GridTopology.h"
#include "BitsetUtils.h"
#include "Cell.h"
#include "Chute.h"
#include "House.h"
#include "SudokuUtils.h"
#include <utility>

using namespace Sudoku;
using namespace Utilities;

namespace
{
Field getFlatHouseId(HouseType houseType, Index index)
{
   const int flatType = static_cast<int>(houseType);
   const auto pos = flatType * NumIndex + index;
   return pos;
}

} // namespace

GridTopology::GridTopology()
{
   // Fields in House
   for (Field field : FieldAll)
   {
      const Cell cell = Cell::get(field);
      m_fieldsInHouse[getFlatHouseId(HouseType::Row, cell.row)].set(field);
      m_fieldsInHouse[getFlatHouseId(HouseType::Col, cell.col)].set(field);
      m_fieldsInHouse[getFlatHouseId(HouseType::Box, cell.box)].set(field);
   }

   // Visibility
   for (Field field : FieldAll)
   {
      const Cell cell = Cell::get(field);
      m_visible[field] |= getHouseFields(House{HouseType::Row, cell.row});
      m_visible[field] |= getHouseFields(House{HouseType::Col, cell.col});
      m_visible[field] |= getHouseFields(House{HouseType::Box, cell.box});
      // By convention
      m_visible[field].reset(field);
   }

   // Chutes
   m_chutes = Chute::getFields();
}

FieldBits GridTopology::getVisibleFields(Field field, bool includeSelf) const
{
   if (!includeSelf)
   {
      return m_visible.at(field);
   }
   FieldBits result = m_visible.at(field);
   result.set(field);
   return result;
}

FieldBits GridTopology::getAllVisibleFields(const FieldBits &fieldBits) const
{
   FieldBits result;
   for (Field field : FieldAll | std::views::filter(Bitset{fieldBits}))
   {
      result |= getVisibleFields(field);
   }
   return result;
}

FieldBits GridTopology::getHouseFields(const House &house) const
{
   const auto pos = getFlatHouseId(house.houseType, house.houseIndex);
   return m_fieldsInHouse.at(pos);
}

FieldBits GridTopology::getChuteFields(ChuteType chute) const
{
   return m_chutes.at(std::to_underlying(chute));
}

FieldBits GridTopology::getBoxFields(Field field) const
{
   return m_fieldsInHouse[getFlatHouseId(HouseType::Box, Cell::get(field).box)];
}

FieldBits GridTopology::getAllBoxFields(FieldBits fields) const
{
   FieldBits result;
   for (Field field : SudokuUtils::FieldBitsToRange(fields))
   {
      result |= getBoxFields(field);
   }
   return result;
}
