#pragma once

#include <cstddef>
#include <cstdint>

#include "TrialRaidDamageData.h"

namespace Sapphire::World::Action
{
  // Exact lookup over the generated trial/raid estimates. Rows are sorted by
  // territory, base, name, level, rank, action and expected potency.
  constexpr const TrialRaidHit* findTrialRaidHit( uint32_t territory, uint32_t baseId, uint32_t nameId,
                                                  uint32_t level, uint32_t rank, uint32_t actionId,
                                                  uint32_t expected )
  {
    constexpr size_t count = sizeof( trialRaidHits ) / sizeof( trialRaidHits[ 0 ] );
    size_t low = 0;
    size_t high = count;
    while( low < high )
    {
      const size_t mid = low + ( high - low ) / 2;
      const auto& hit = trialRaidHits[ mid ];
      const uint32_t hTerritory = hit.territory;
      const uint32_t hBaseId = hit.baseId;
      const uint32_t hNameId = hit.nameId;
      const uint32_t hLevel = hit.level;
      const uint32_t hRank = hit.rank;
      const uint32_t hActionId = hit.actionId;
      const uint32_t hExpected = hit.expected;
      const bool before =
        hTerritory != territory ? hTerritory < territory :
        hBaseId != baseId ? hBaseId < baseId :
        hNameId != nameId ? hNameId < nameId :
        hLevel != level ? hLevel < level :
        hRank != rank ? hRank < rank :
        hActionId != actionId ? hActionId < actionId :
        hExpected < expected;
      if( before )
        low = mid + 1;
      else
        high = mid;
    }

    if( low == count )
      return nullptr;
    const auto& hit = trialRaidHits[ low ];
    return hit.territory == territory && hit.baseId == baseId && hit.nameId == nameId &&
           hit.level == level && hit.rank == rank && hit.actionId == actionId &&
           hit.expected == expected ? &hit : nullptr;
  }

  constexpr uint16_t trialRaidPotency( uint32_t territory, uint32_t baseId, uint32_t nameId,
                                       uint32_t level, uint32_t rank, uint32_t actionId, uint16_t potency )
  {
    if( !potency )
      return potency;
    const auto hit = findTrialRaidHit( territory, baseId, nameId, level, rank, actionId, potency );
    return hit ? hit->potency : potency;
  }
}
