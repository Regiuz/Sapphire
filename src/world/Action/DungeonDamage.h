#pragma once

#include "DungeonDamageData.h"

namespace Sapphire::World::Action
{
  // Resolve only the standard 110-potency swing. Explicit action and encounter
  // potencies already describe a particular mechanic or monster.
  constexpr uint16_t dungeonAutoPotency( uint32_t territory, uint32_t level, uint32_t rank,
                                        uint32_t baseId, uint32_t nameId, uint32_t actionId,
                                        uint16_t potency )
  {
    const bool missingSwing = !potency && ( actionId == 1882 || actionId == 878 );
    if( ( potency != 110 && !missingSwing ) || !baseId || !nameId )
      return potency;

    for( const auto& duty : dungeonDuties )
    {
      if( duty.territory != territory || duty.level != level )
        continue;

      const auto baseline = rank == 3 ? duty.pack : duty.boss;
      if( !baseline )
        return potency;

      for( const auto& enemy : dungeonEnemies )
      {
        if( enemy.territory > territory )
          break;
        if( enemy.territory != territory || enemy.baseId != baseId || enemy.nameId != nameId )
          continue;

        // Some spawns still use the generic attack (7) instead of their retail swing.
        if( enemy.rank != rank || ( actionId != 7 && actionId != enemy.actionId ) )
          return potency;
        return static_cast< uint16_t >( ( baseline * enemy.perMille + 500u ) / 1000u );
      }

      // Never infer boss strength from rank alone. Adds and encounter objects
      // can share the ranks used by bosses.
      if( rank == 3 && ( actionId == 7 || ( actionId >= 870 && actionId <= 873 ) ) )
        return baseline;
      break;
    }
    return potency;
  }
}
