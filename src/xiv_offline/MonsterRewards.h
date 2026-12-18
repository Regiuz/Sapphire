#pragma once

#include <Actor/BNpc.h>
#include <Exd/ExdData.h>
#include <Service.h>

namespace Sapphire::World
{
  inline uint32_t monsterBaseExp( const Entity::BNpc& npc )
  {
    auto& data = Common::Service< Data::ExdData >::ref();
    // Sastasha's client sheet gives a dungeon total but no per-kill breakdown.
    // Estimate a full clear at ~70 ordinary kills, 5 shares for Chopper and
    // 10 for Denn. Repeatable shade seekers keep their level-based reward.
    if( npc.getTerritoryTypeId() == 157 && npc.getBNpcNameId() != 1209 )
    {
      auto dungeon = data.getRow< Excel::InstanceContent >( 4 );
      if( dungeon && dungeon->data().Reward.TotalExp )
      {
        const uint32_t shares = npc.getLayoutId() == 4035011 ? 5 : npc.getLayoutId() == 3978771 ? 10 : 1;
        return dungeon->data().Reward.TotalExp * shares / 100;
      }
    }

    if( npc.getTerritoryTypeId() == 164 )
    {
      // 3.35 GainExpMsg reports the final award and bonus percentage.
      // Undo the recorded character's bonus before applying local rates.
      // 5449 at +135%, then 2080 / 166 / 1041 at +170% (nearest integer).
      if( npc.getBNpcNameId() == 73 )
        return 2319;
      if( npc.getBNpcNameId() == 455 )
        return 770;
      // The roaming and summoned mitelings share a name but have different bases.
      if( npc.getBNpcNameId() == 79 || npc.getBNpcNameId() == 119 || npc.getBNpcNameId() == 456 ||
          npc.getBNpcNameId() == 110 || npc.getBNpcBaseId() == 127 )
        return 61;
      return 386;
    }

    auto growth = data.getRow< Excel::ParamGrow >( npc.getLevel() );
    return growth ? growth->data().BaseExp : 0;
  }
}
