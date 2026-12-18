#pragma once

#include <Actor/BNpc.h>
#include <Exd/ExdData.h>
#include <Service.h>

namespace Sapphire::World
{
  inline uint32_t monsterBaseExp( const Entity::BNpc& npc )
  {
    auto& data = Common::Service< Data::ExdData >::ref();
    // Keep the sheet-based estimate for unidentified kills. Repeatable
    // shade seekers keep their level-based reward.
    if( npc.getTerritoryTypeId() == 157 && npc.getBNpcNameId() != 1209 )
    {
      // Denn's source-linked award was 7,332 at +120%. The separate
      // 3,400 first-clear reward is handled by the duty.
      if( npc.getLayoutId() == 3978771 )
        return 3333;
      auto dungeon = data.getRow< Excel::InstanceContent >( 4 );
      if( dungeon && dungeon->data().Reward.TotalExp )
      {
        const uint32_t shares = npc.getLayoutId() == 4035011 ? 5 : 1;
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
