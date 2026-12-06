#include "StrongLinkNetworks.h"
#include "BilocationFields.h"
#include "BivalueFields.h"
#include "CandidatesGrid.h"
#include "FieldsInfo.h"
#include "UniqueSorted.h"

using namespace Sudoku;

StrongLinkNetworks::StrongLinkNetworks(const FieldsInfo &finfo, Value value)
    : StrongLinkNetworks(finfo.getGrid(), finfo.getBilocationFields(), finfo.getBivalueFields(), value)
{
}

StrongLinkNetworks::StrongLinkNetworks(const CandidatesGrid &grid, const BilocationFields &bilocationFields,
                                       const BivalueFields &bivalueFields, Value value)
{
   auto links = bilocationFields.getLinks(value);
   //  Remaining value pair links
   for (const auto &ovp : bivalueFields.get())
   {
      if (ovp.valueMin == value || ovp.valueMax == value)
      {
         for (const OrderedFieldPair &ovp : bivalueFields.getFieldPairsContaining(ovp))
         {
            const Link link(OrderedFieldPair{ovp.fieldMin, ovp.fieldMax}, LinkType::Strong);
            links.push_back(link);
         }
      }
   }
   Utilities::UniqueSorted(links);
   m_networks = Network::create(links);
}

const std::vector<Network> &StrongLinkNetworks::get() const
{
   return m_networks;
}
