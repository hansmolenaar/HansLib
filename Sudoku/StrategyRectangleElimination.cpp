#include "StrategyRectangleElimination.h"
#include "ColorField.h"
#include "FieldsInfo.h"
#include "GridTopology.h"
#include "House.h"
#include "Logging.h"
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

void CollectNetworkValue(RectangleElimination re, const Network &network, const FieldsInfo &finfo,
                         const ColorField &colorField, const House &box, FieldValues &fieldValues)
{
   const GridTopology &topology = finfo.getTopology();
   const FieldBits wing2Fields = finfo.getActiveFieldsWithValue(re.value) & topology.getHouseFields(re.line2) &
                                 ~topology.getHouseFields(re.boxToClear);
   if (wing2Fields.none())
   {
      return;
   }
   const auto wing1Color = colorField.get(re.wing1);
   const FieldBits networkFields = colorField.getFieldsWithColor(getOtherColor(wing1Color));
   for (Field hinge : FieldBitsToRange(networkFields))
   {
      re.hinge = hinge;
      const FieldBits weakLinked = topology.getVisibleFields(hinge) & wing2Fields & ~network.getFields();
      for (Field wing2 : SudokuUtils::FieldBitsToRange(weakLinked))
      {
         re.wing2 = wing2;
         const auto nChanged = fieldValues.add(wing2, re.value);
         if (Logging::getDoLog() && nChanged > 0)
         {
            Logging logMessage;
            logMessage.numChanges = nChanged;
            logMessage.strategyName = GetName();
            logMessage.info << "Hinge " << Cell::get(re.hinge);
            logMessage.info << " wing 1 " << Cell::get(re.wing1);
            logMessage.info << " wing 2 " << Cell::get(re.wing2);
            logMessage.info << " with value " << re.value;
            std::cout << logMessage;
         }
      }
   }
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
   retval.boxToClear = House::getFromFieldAndType(notVisbleToWing1.front(), HouseType::Box);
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
   const ColorField colorField = Network::setColors(network);

   for (Field wing1 : SudokuUtils::FieldBitsToRange(networkFields))
   {
      // field is in the network
      const FieldBits visibleToWing1 =
          ~boxNetworkFields & topology.getVisibleFields(wing1) & finfo.getActiveFieldsWithValue(value);
      for (Index b : IndexAll)
      {
         const House box{HouseType::Box, b};
         const FieldBits activeBoxFields = topology.getHouseFields(box) & finfo.getActiveFieldsWithValue(value);
         if ((visibleToWing1 & activeBoxFields).none())
         {
            continue;
         }
         const auto re = analyzeBox(value, wing1, activeBoxFields);
         if (re.has_value())
         {
            CollectNetworkValue(re.value(), network, finfo, colorField, box, fieldValues);
         }
      }
   }
}
