#pragma once

#include <ForwardsZone.h>
#include <string>

namespace Sapphire::World::BattleLeve
{
  bool handleCommand( Entity::Player& player, const std::string& message );
  void update( Entity::Player& player, uint64_t tick );
  void credit( Entity::Player& player, Entity::BNpc& enemy );
  void leave( Entity::Player& player );
}
