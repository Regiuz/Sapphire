#pragma once

#include <Actor/BNpc.h>
#include "OfflineRules.h"
#include <Exd/ExdData.h>
#include <Service.h>

namespace Sapphire::World
{
  // GainExpMsg carries the earned bonus separately. The configured offline
  // rate is already in the amount and is never advertised as a player buff.
  inline uint32_t monsterBonusPercent( const Entity::Chara& player )
  {
    const auto bonus = player.getModifier( Common::ParamModifier::EXPBonus );
    return bonus > 0 ? static_cast< uint32_t >( std::min( bonus, 65535.f ) ) : 0;
  }

  inline uint32_t withMonsterBonus( uint32_t amount, uint32_t bonusPercent )
  {
    return OfflineRules::scale( amount, 100 + bonusPercent );
  }

  // Rounded median of source-linked GainExpMsg amounts with the recorded
  // percentage removed. Restrict matches to the battle and both BNpc IDs.
  constexpr uint32_t questBattleBaseExp( uint32_t territory, uint32_t base, uint32_t name )
  {
    switch( territory )
    {
      case 234: // Trial by Water
        if( base == 142 && name == 298 ) return 83;
        if( base == 56 && name == 1681 ) return 69;
        break;
      case 235: // In Nature's Embrace
        if( base == 1930 && name == 1709 ) return 110;
        if( base == 596 && name == 301 ) return 156;
        break;
      case 285: // Tactical Planning
        if( base == 1950 && name == 2047 ) return 90;
        if( base == 1949 && name == 2046 ) return 95;
        break;
      case 289: // Wind Trial
        if( base == 115 && name == 1659 ) return 8;
        break;
      case 291: // Like Mother, Like Daughter
        if( base == 1919 && name == 1683 ) return 118;
        break;
      case 319: // Seer Folly
        if( base == 201 && name == 1680 ) return 90;
        if( base == 130 && name == 1678 ) return 156;
        if( base == 56 && name == 1679 ) return 156;
        if( base == 40 && name == 1677 ) return 133;
        if( base == 11 && name == 1674 ) return 200;
        break;
      case 320: // Heart of the Forest
        if( base == 1927 && name == 1701 ) return 300;
        if( base == 1929 && name == 1705 ) return 285;
        if( base == 213 && name == 1703 ) return 301;
        if( base == 1451 && name == 1704 ) return 301;
        break;
    }
    return 0;
  }

  inline uint32_t monsterBaseExp( const Entity::BNpc& npc )
  {
    auto& data = Common::Service< Data::ExdData >::ref();
    if( const auto exp = questBattleBaseExp( npc.getTerritoryTypeId(), npc.getBNpcBaseId(), npc.getBNpcNameId() ) )
      return exp;
    // Keep the sheet-based estimate for unidentified kills. Repeatable
    // shade seekers keep their level-based reward.
    if( npc.getTerritoryTypeId() == 157 && npc.getBNpcNameId() != 1209 )
    {
      // Denn's source-linked award was 7,332 at +120%. The separate
      // 3,400 first-clear reward is handled by the duty.
      if( npc.getLayoutId() == 3978771 )
        return 3333;
      // The unseal clip creates Chopper's coffer (4066091) two seconds
      // before the 2,444 award at +120%. The kill's spawn is outside the clip.
      if( npc.getLayoutId() == 4035011 )
        return 1111;
      auto dungeon = data.getRow< Excel::InstanceContent >( 4 );
      if( dungeon && dungeon->data().Reward.TotalExp )
        return dungeon->data().Reward.TotalExp / 100;
    }

    if( npc.getTerritoryTypeId() == 441 )
    {
      // Match boss layouts, since Tioman's wings and invisible helpers also
      // share the boss's name. Include the authored and recorded layout IDs.
      switch( npc.getLayoutId() )
      {
        case 70003716: case 5777779: return 30113; // Raskovnik, 45,170 at +50%
        case 70003733: case 5777981: return 46640; // Myath, 69,960 at +50%
        case 70003742: case 5778002: return 83158; // Tioman, 124,737 at +50%
      }
      switch( npc.getBNpcNameId() )
      {
        // 3,994 at +50%, 4,528 at +70% and 4,795 at +80%.
        case 3799: case 3805: case 3806: case 3807: case 3808:
        case 3811: case 3814: case 3815: case 3816: return 2663;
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
