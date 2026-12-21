#pragma once

#include <cstdint>
#include "ForwardsZone.h"

namespace Sapphire::World::AI
{
  // A floor trap has no hate target. Its fuse and cooldown belong to one
  // actor, even when several spawned pods share the same layout.
  struct DungeonHazard
  {
    uint16_t actionId{}, potency{}, triggerRange{};
    uint32_t fuseMs{}, cooldownMs{};
    uint64_t deadline{};
    bool armed{};

    static DungeonHazard find( uint32_t territory, uint32_t name, uint32_t base );
    bool singleUse() const { return cooldownMs == 0; }
    bool ready( uint64_t now, bool inRange );
    void update( Entity::BNpc& actor, uint64_t now );
  };
}
