#pragma once

#include "Traits.h"
#include <Action/ActionResultBuilder.h>
#include <Actor/Player.h>
#include <StatusEffect/StatusEffect.h>
#include <Util/Util.h>

namespace Sapphire::World::Action::Monk
{
  constexpr uint16_t Opo = 107, Raptor = 108, Coeurl = 109, Balance = 110;
  constexpr uint16_t Lightning = 111, FirstChakra = 793, FifthChakra = 797;
  constexpr uint32_t Buff = static_cast< uint32_t >( Common::StatusEffectFlag::BuffCategory ) |
                            static_cast< uint32_t >( Common::StatusEffectFlag::RemoveOnDeath );

  inline bool canUse( Entity::Player& player, uint32_t id )
  {
    switch( id )
    {
      case 54: case 61: case 72: return player.hasStatusEffect( Raptor ) || player.hasStatusEffect( Balance );
      case 56: case 66: case 70: return player.hasStatusEffect( Coeurl ) || player.hasStatusEffect( Balance );
      case 58: return player.canHaymaker( Common::Util::getTimeMs() );
      case 71: return !player.hasStatusEffectByFlag( Common::StatusEffectFlag::LockMovement );
      case 3543: return player.hasStatusEffect( Lightning + 2 );
      case 3544: case 3547: return player.hasStatusEffect( FifthChakra );
      case 3546: return !player.hasStatusEffect( FifthChakra );
      case 4262: return !player.hasStatusEffect( Balance );
      default: return true;
    }
  }

  inline void advance( Entity::Player& player, uint32_t id, ActionResultBuilder& results )
  {
    if( id == 4262 )
    {
      const auto next = player.hasStatusEffect( Opo ) ? Raptor : player.hasStatusEffect( Raptor ) ? Coeurl : Opo;
      player.removeStatusEffectById( { Opo, Raptor, Coeurl } );
      results.applyStatusEffectSelf( next, 10000, 0, {}, Buff, true );
      return;
    }
    uint16_t next = FirstChakra;
    for( uint16_t status = FirstChakra; status < FifthChakra; ++status )
      if( player.hasStatusEffect( status ) )
        next = status + 1;
    player.removeStatusEffectById( { 793, 794, 795, 796 } );
    results.applyStatusEffectSelf( next, 0, 0, {}, Buff | static_cast< uint32_t >( Common::StatusEffectFlag::Permanent ), true );
  }

  inline void finishStrike( Entity::Player& player, uint32_t id, ActionResultBuilder& results )
  {
    if( id == 3543 )
      player.removeSingleStatusEffectById( Lightning + 2 );
    if( id != 56 && id != 66 && id != 70 )
      return;

    const auto level = traitLevel( player, Common::ClassJob::Pugilist );
    const int cap = 1 + ( level >= 20 ) + ( level >= 40 );
    const int current = player.hasStatusEffect( 113 ) ? 3 : player.hasStatusEffect( 112 ) ? 2 :
                        player.hasStatusEffect( 111 ) ? 1 : 0;
    const int tier = std::min( cap, current + 1 );
    player.removeStatusEffectById( { 111, 112, 113 } );
    results.applyStatusEffectSelf( 110 + tier, 14000, 0, { { Common::ParamModifier::DamageDealtPercent, 10 * tier } },
                                   Buff, true );
  }
}
