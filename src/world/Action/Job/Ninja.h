#pragma once

#include <Action/ActionResultBuilder.h>
#include <Actor/Player.h>
#include <Network/Util/PacketUtil.h>
#include <StatusEffect/StatusEffect.h>
#include <Util/Util.h>

namespace Sapphire::World::Action::Ninja
{
  constexpr uint16_t Mudra = 496, Kassatsu = 497, Huton = 500, Suiton = 507, Hidden = 614;
  constexpr uint8_t MudraSlot = 6; // EXD recast group 7
  constexpr uint8_t Failed = 255;

  constexpr uint8_t sign( uint32_t id )
  {
    return id == 2259 ? 1 : id == 2261 ? 2 : id == 2263 ? 3 : 0;
  }

  // Keep the newest sign in the low two bits. A repeated sign or a fourth
  // sign stays failed until Rabbit Medium is cast or the sequence expires.
  constexpr uint8_t append( uint8_t sequence, uint8_t input )
  {
    if( !input || input > 3 || sequence >= 16 || ( sequence & 3 ) == input || sequence >> 2 == input )
      return Failed;
    return static_cast< uint8_t >( ( sequence << 2 ) | input );
  }

  constexpr uint16_t resolve( uint8_t sequence )
  {
    if( !sequence ) return 0;
    if( sequence == Failed ) return 2272;
    if( sequence < 4 ) return 2265;
    return ( sequence < 16 ? 2265 : 2268 ) + ( sequence & 3 );
  }

  constexpr bool result( uint32_t id ) { return id >= 2265 && id <= 2272; }

  inline uint8_t sequence( Entity::Player& player )
  {
    auto effect = player.getStatusEffectById( Mudra );
    if( !effect || effect->getStartTimeMs() + effect->getDuration() <= Common::Util::getTimeMs() )
      return 0;
    return static_cast< uint8_t >( effect->getParam() );
  }

  inline bool canUse( Entity::Player& player, uint32_t id )
  {
    if( sign( id ) || result( id ) )
    {
      if( player.getClass() != Common::ClassJob::Ninja ) return false;
      if( result( id ) ) return resolve( sequence( player ) ) == id;
      return !player.hasStatusEffect( Mudra ) || sequence( player );
    }
    switch( id )
    {
      case 2260: return false; // Must have been resolved before targeting.
      case 2245: return !player.isInCombat();
      case 2250: case 2258: return player.hasStatusEffect( Hidden ) || player.hasStatusEffect( Suiton );
      case 2262: return !player.hasStatusEffectByFlag( Common::StatusEffectFlag::LockMovement );
      default: return true;
    }
  }

  inline void gesture( Entity::Player& player, uint32_t id, ActionResultBuilder& results )
  {
    // All gestures share the original five-second window.
    const auto effect = player.getStatusEffectById( Mudra );
    const auto value = append( sequence( player ), sign( id ) );
    if( effect )
    {
      effect->setParam( value );
      player.sendStatusEffectUpdate();
    }
    else
      results.applyStatusEffectSelf( Mudra, 5000, value, {}, 32769, true );
  }

  inline void finish( Entity::Player& player, uint32_t id, bool combatAction )
  {
    if( result( id ) )
    {
      player.removeSingleStatusEffectById( Mudra );
      player.removeSingleStatusEffectById( Kassatsu );
    }
    else if( combatAction && !sign( id ) )
    {
      if( auto pending = player.getStatusEffectById( Mudra ); pending && pending->getParam() != Failed )
      {
        pending->setParam( Failed );
        player.sendStatusEffectUpdate();
      }
    }
    if( id == 2264 )
    {
      player.setRecastGroup( MudraSlot, 0.f );
      Network::Util::Packet::sendRecastGroups( player );
    }
    if( id == 2250 || id == 2258 )
      player.removeStatusEffectById( { Hidden, Suiton } );
  }
}
