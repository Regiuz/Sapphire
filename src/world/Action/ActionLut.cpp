#include <cassert>
#include "ActionLut.h"

using namespace Sapphire;
using namespace Sapphire::World::Action;

bool ActionEntry::isValid() const
{
  return potency || comboPotency || flankPotency || frontPotency || rearPotency || curePotency ||
         restoreMPPercentage || restoreTP || drawIn || cleanse || interruptCast || !statuses.caster.empty() || !statuses.target.empty();
}

bool ActionLut::validEntryExists( uint16_t actionId )
{
  const auto& map = lut();
  auto it = map.find( actionId );
  return it != map.end() && it->second.isValid();
}

const ActionEntry& ActionLut::getEntry( uint16_t actionId )
{
  auto& map = lut();
  auto it = map.find( actionId );

  assert( it != map.end() );

  return it->second;
}

Sapphire::Common::StatusRefreshPolicy Sapphire::World::Action::getStatusRefreshPolicy(
  uint8_t statusRefreshPolicy, bool sameSource )
{
  uint8_t policy = sameSource ? statusRefreshPolicy >> 4 : statusRefreshPolicy & 0x0F;
  return static_cast< Sapphire::Common::StatusRefreshPolicy >( policy );
}
