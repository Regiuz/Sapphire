#pragma once

#include <ForwardsZone.h>
#include <string>

namespace Sapphire::World::Workshop
{
  bool handleCommand( Entity::Player& player, const std::string& message );
  void wear( Entity::Player& player );
  void logout( Entity::Player& player );
}
