#pragma once

#include <ForwardsZone.h>
#include <string>
#include <cstdint>

namespace Sapphire::World::Workshop
{
  bool handleCommand( Entity::Player& player, const std::string& message );
  void startCraft( Entity::Player& player, uint32_t mode, uint32_t recipe, uint32_t count );
  void openGatheringLog( Entity::Player& player );
  void wear( Entity::Player& player );
  void logout( Entity::Player& player );
}
