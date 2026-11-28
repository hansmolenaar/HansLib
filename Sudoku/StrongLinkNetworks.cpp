#include "StrongLinkNetworks.h"
#include "BilocationFields.h"

using namespace Sudoku;

StrongLinkNetworks::StrongLinkNetworks(const BilocationFields &bilocationFields, Value value)
{
   const auto links = bilocationFields.getLinks(value);
   m_networks = Network::create(links);
}

const std::vector<Network> &StrongLinkNetworks::get() const
{
   return m_networks;
}
