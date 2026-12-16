#pragma once

#include <Common.h>
#include "ForwardsZone.h"

namespace Sapphire::Entity
{
  // Owned by a BNpc, never inserted into a cell, enmity table or controller registry.
  struct SubActor {
    std::string name;
    uint8_t ordinal;
    Common::Vector3 pos;
    float rot;
    World::Action::ActionPtr pAction;

    void update();
    void interrupt();
  };
}// namespace Sapphire::Entity
