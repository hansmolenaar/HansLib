#pragma once

#include <array>
#include <bitset>
#include <ranges>
#include <stdexcept>

namespace Sudoku
{
using Value = unsigned short; // 1..9
constexpr Value NumValue{9};
constexpr Value ValueUndefined{0};
constexpr auto ValueAll = std::ranges::iota_view{static_cast<Value>(1), static_cast<Value>(NumValue + 1)};
using ValueBits = std::bitset<NumValue + 1>;
constexpr char ValueUndefinedChar = '.';

using Index = unsigned short; // 0..8
constexpr Index NumIndex(9);
constexpr Index IndexUndefined = NumIndex;
constexpr auto IndexAll = std::ranges::iota_view{static_cast<Index>(0), NumIndex};

using Field = unsigned short; // 0..80
constexpr Field NumField = NumIndex * NumIndex;
constexpr Field FieldUndefined = NumField;
constexpr auto FieldAll = std::ranges::iota_view{static_cast<Field>(0), NumField};
using FieldBits = std::bitset<NumField>;

using BoxIndex = unsigned short; // 0..2
constexpr BoxIndex NumBoxIndex(3);
constexpr auto BoxIndexAll = std::ranges::iota_view{static_cast<BoxIndex>(0), NumBoxIndex};

constexpr auto NumCellsInHouse = NumIndex;
enum class HouseType
{
   Row,
   Col,
   Box
};
constexpr std::array<HouseType, 3> HouseTypeAll = {HouseType::Row, HouseType::Col, HouseType::Box};
constexpr Index NumHouse = 3 * NumIndex;

constexpr inline HouseType OtherHouseLineType(HouseType type)
{
   if (type == HouseType::Row)
      return HouseType::Col;
   if (type == HouseType::Col)
      return HouseType::Row;
   throw std::runtime_error("OtherHouseLineType input should be row or col");
}

using FieldValueCount = unsigned short;
constexpr FieldValueCount FieldValueCountMax = NumField * NumValue;

enum class LinkType
{
   Strong,
   Weak
};

enum class ChuteType : unsigned short
{
   Horizontal0,
   Horizontal1,
   Horizontal2,
   Vertical0,
   Vertical1,
   Vertical2,
};
constexpr Index NumChute = 6;
constexpr std::array<ChuteType, NumChute> ChuteAll = {ChuteType::Horizontal0, ChuteType::Horizontal1,
                                                      ChuteType::Horizontal2, ChuteType::Vertical0,
                                                      ChuteType::Vertical1,   ChuteType::Vertical2};
constexpr Field NumCellsInChute = 27;

} // namespace Sudoku
