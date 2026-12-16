#pragma once

#include <ForwardsZone.h>
#include <cstdint>
#include <string>

namespace Sapphire::World
{
  struct DutyParty {
    uint8_t slots{};
    uint8_t tanks{};
    uint8_t healers{};
    uint8_t damage{};

    uint8_t size() const;
  };

  namespace OfflineDuty
  {
    std::string selectParty( Entity::Player& player, uint32_t conditionId, bool undersized, DutyParty& party );
  }
}// namespace Sapphire::World
