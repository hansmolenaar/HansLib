#include "StrategyRectangleElimination.h"
#include "FieldsInfo.h"
#include "GridTopology.h"
#include "House.h"
#include "MyAssert.h"
#include "StrongLinkNetworks.h"
#include "SudokuDefines.h"
#include "SudokuUtils.h"
#include "Visibility.h"

#include <optional>
#include <string>

using namespace Sudoku;
using namespace SudokuUtils;
using namespace Utilities;

namespace
{

std::string GetName()
{
   return "Rectangle Elimination";
}
}; // namespace

std::string StrategyRectangleElimination::getName() const
{
   return GetName();
}

std::optional<RectangleElimination> StrategyRectangleElimination::analyzeBox(Value value, Field wing1, FieldBits box)
{
   MyAssert(!box.test(wing1));
   if (box.none())
   {
      return {};
   }
   boost::container::static_vector<Field, NumCellsInHouse> notVisbleToWing1;
   std::optional<House> line1;
   for (Field f : FieldBitsToRange(box))
   {
      const auto visibility = Visibility::areVisibleViaLine(wing1, f);
      if (visibility.has_value())
      {
         const House line = House::getFromFieldAndType(wing1, visibility.value());
         if (!line1.has_value())
         {
            line1 = line;
         }
         MyAssert(line1.value() == line);
      }
      else
      {
         notVisbleToWing1.push_back(f);
      }
   }
   if (notVisbleToWing1.empty() || !line1.has_value())
   {
      return {};
   }

   const HouseType line2Type = OtherHouseLineType(line1.value().houseType);
   std::optional<House> line2;
   for (Field f : notVisbleToWing1)
   {
      if (!line2.has_value())
      {
         line2 = House::getFromFieldAndType(f, line2Type);
      }
      if (line2.value().houseIndex != Cell::get(f)[line2Type])
      {
         // More than 1 perpendicular line
         return {};
      }
   }
   RectangleElimination retval;
   retval.value = value;
   retval.wing1 = wing1;
   retval.line1 = line1.value();
   retval.line2 = line2.value();
   return retval;
}

HouseType Sudoku::OtherHouseLineType(HouseType type)
{
   if (type == HouseType::Row)
      return HouseType::Col;
   if (type == HouseType::Col)
      return HouseType::Row;
   throw std::runtime_error("OtherHouseLineType input should be row or col");
}

void StrategyRectangleElimination::collect(const FieldsInfo &finfo, FieldValues &fieldValues)
{
   for (Value value : ValueAll)
   {
      const StrongLinkNetworks sln(finfo, value);
      for (const auto &network : sln.get())
      {
         collectFromNetwork(finfo, value, network, fieldValues);
      }
   }
}

void StrategyRectangleElimination::collectFromNetwork(const FieldsInfo &finfo, Value value, const Network &network,
                                                      FieldValues &fieldValues)
{
   const GridTopology &topology = finfo.getTopology();
   const FieldBits networkFields = network.getFields();
   const FieldBits boxNetworkFields = topology.getAllBoxFields(networkFields);

   // const ColorField colorField = Network::setColors(network);
   for (Field wing1 : SudokuUtils::FieldBitsToRange(networkFields))
   {
      // field is in the network
      const FieldBits visibleToWing1 =
          ~boxNetworkFields & topology.getVisibleFields(wing1) & finfo.getActiveFieldsWithValue(value);
      for (Index box : IndexAll)
      {
         const FieldBits boxBits = topology.getHouseFields(House{HouseType::Box, box});
         const FieldBits inBox = boxBits & visibleToWing1;
         if (inBox.none())
         {
            continue;
         }
      }
      //      const auto color = colorField.get(field);
   }

   // Divide fields of network in 2 groups according to color
   //  Loop over over fields in networ
   //       Find fields with value that are visible, but not in any network box
   //         Analyze all the boxes: which fields with value are not on the line? Note 1 <= n <= 2. Are they all
   //         on the same perpendicular line? If so, store that perp line.
   //           Find field values on that perp line that : are not in the intersection box and  not in any network
   //           box.
   //             Is a field value visible to a field in the network with a different color? If so, we are in
   //             business: mark it for elimination
}
