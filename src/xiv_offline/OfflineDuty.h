#pragma once

#include <ForwardsZone.h>
#include <cstdint>
#include <string>
#include <vector>

namespace Sapphire::World
{
  struct DutyParty {
    // Retained companions and all originally called slots, including reserves.
    uint8_t slots{};
    uint8_t calledSlots{};
    uint8_t level{};
    // Zero entries are unused or retained. The next two groups start at slots 7 and 15.
    std::vector< int > guestRoles;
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
