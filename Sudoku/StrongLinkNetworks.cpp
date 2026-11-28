#include "StrongLinkNetworks.h"
#include "BilocationFields.h"
#include "BivalueFields.h"
#include "CandidatesGrid.h"
#include "Visibility.h"

#include <optional>
#include <set>

using namespace Sudoku;

StrongLinkNetworks::StrongLinkNetworks(const CandidatesGrid &grid, const BilocationFields &bilocationFields,
                                       const BivalueFields &bivalueFields, Value value)
{
   std::set<Link> bivalueLinkDone;
   auto bilocationlinks = bilocationFields.getLinks(value);
   std::set<Link> bll(bilocationlinks.begin(), bilocationlinks.end());
   size_t prvSize = 0;
   while (bll.size() > prvSize)
   {
      prvSize = bll.size();

      for (const auto &link : bll)
      {
         for (auto field : {link.cellMin.field, link.cellMax.field})
         {
            const auto valuePair = grid[field].isOrderedValuePair();
            if (valuePair.has_value())
            {
               const auto &fields = bivalueFields.getFieldsContaining(valuePair.value());
               for (Field f : fields)
               {
                  if (Visibility::areVisible(field, f))
                  {
                     const Link link(OrderedFieldPair{f, field}, LinkType::Strong);
                     bll.insert(link);
                     bivalueLinkDone.insert(link);
                  }
               }
            }
         }
      }
   }
   m_networks = Network::create(std::vector<Link>(bll.begin(), bll.end()));
   // Remaining value pair links
   for (const auto &ovp : bivalueFields.get())
   {
      if (ovp.valueMin == value || ovp.valueMax == value)
      {
         std::vector<Link> valuePairLinks;
         for (const OrderedFieldPair &ovp : bivalueFields.getFieldPairsContaining(ovp))
         {
            const Link link(OrderedFieldPair{ovp.fieldMin, ovp.fieldMax}, LinkType::Strong);
            if (!bivalueLinkDone.contains(link))
            {
               valuePairLinks.push_back(link);
            }
         }
         const auto bvlNetwork = Network::create(valuePairLinks);
         m_networks.insert(m_networks.end(), bvlNetwork.begin(), bvlNetwork.end());
      }
   }
}

const std::vector<Network> &StrongLinkNetworks::get() const
{
   return m_networks;
}
