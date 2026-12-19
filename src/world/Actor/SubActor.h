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
    // A nonzero ID identifies an independent cast source on the client.
    // Enmity and damage still belong to the encounter's BNpc.
    uint32_t actorId{ 0 };

    void update();
    void interrupt();
  };
}// namespace Sapphire::Entity
