#pragma once

#include <cstddef>
#include <cstdint>

#include "DungeonBossDamageData.h"

namespace Sapphire::World::Action
{
  // Illuminati commander's Goblin Rush in Brayflox's Longstop (Hard) lands three hits.
  constexpr bool dungeonBossTripleStrike( uint32_t territory, uint32_t baseId, uint32_t nameId,
                                          uint32_t level, uint32_t actionId )
  {
    return territory == 362 && baseId == 2791 && nameId == 2548 && level == 50 && actionId == 2181;
  }

  // A zero action key identifies the actor's basic swing. Named actions require
  // the original potency so a scripted variant keeps its own damage.
  constexpr const DungeonBossHit* findDungeonBossHit( uint32_t territory, uint32_t baseId, uint32_t nameId,
                                                   uint32_t level, uint32_t actionId )
  {
    constexpr size_t count = sizeof( dungeonBossHits ) / sizeof( dungeonBossHits[ 0 ] );
    size_t low = 0;
    size_t high = count;
    while( low < high )
    {
      const size_t mid = low + ( high - low ) / 2;
      const auto& hit = dungeonBossHits[ mid ];
      const uint32_t hTerritory = hit.territory;
      const uint32_t hBaseId = hit.baseId;
      const uint32_t hNameId = hit.nameId;
      const uint32_t hLevel = hit.level;
      const uint32_t hActionId = hit.actionId;
      const bool before =
        hTerritory != territory ? hTerritory < territory :
        hBaseId != baseId ? hBaseId < baseId :
        hNameId != nameId ? hNameId < nameId :
        hLevel != level ? hLevel < level :
        hActionId < actionId;
      if( before )
        low = mid + 1;
      else
        high = mid;
    }

    if( low == count )
      return nullptr;
    const auto& hit = dungeonBossHits[ low ];
    return hit.territory == territory && hit.baseId == baseId && hit.nameId == nameId &&
           hit.level == level && hit.actionId == actionId ? &hit : nullptr;
  }

  constexpr uint16_t dungeonBossPotency( uint32_t territory, uint32_t baseId, uint32_t nameId,
                                        uint32_t level, uint32_t actionId, uint16_t potency )
  {
    if( !potency || !actionId )
      return potency;
    const auto hit = findDungeonBossHit( territory, baseId, nameId, level, actionId );
    return hit && hit->expected == potency ? hit->potency : potency;
  }

  constexpr uint16_t dungeonSwingPotency( uint32_t territory, uint32_t baseId, uint32_t nameId,
                                         uint32_t level, uint32_t rank, uint32_t actionId, uint16_t potency )
  {
    if( !potency )
      return potency;
    const auto hit = findDungeonBossHit( territory, baseId, nameId, level, 0 );
    return hit && hit->rank == rank && ( actionId == 7 || actionId == hit->swing ) ? hit->potency : potency;
  }
}
