#pragma once

#include <ForwardsZone.h>

namespace Sapphire::World::Action::AdditionalActions
{
  bool update( Entity::Player& player, uint32_t mode, uint32_t slot, uint32_t value );
  bool canUse( Entity::Player& player, uint32_t actionId );
}// namespace Sapphire::World::Action::AdditionalActions
