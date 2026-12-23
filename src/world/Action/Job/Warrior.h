#pragma once

#include <Common.h>
#include "ForwardsZone.h"
#include <cstdint>
#include <unordered_map>
#include <string>
#include <vector>

namespace Sapphire::World::Action
{
  class Warrior
  {
    public:
      static void onAction( Entity::Player& player, Action& action );

      // Returns true when reusing the active stance cancels it.
      static bool toggle( Entity::Player& player, Action& action );
  };
}
