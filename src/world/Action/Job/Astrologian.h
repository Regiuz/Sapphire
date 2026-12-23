#pragma once

#include "Arcanist.h"
#include <Network/Util/PacketUtil.h>
#include <Util/UtilMath.h>

namespace Sapphire::World::Action::Astrologian
{
  using Common::ParamModifier;
  constexpr uint16_t Drawn = 913, Held = 920, Enhanced = 816, Expanded = 817, Extended = 818;
  constexpr uint16_t Diurnal = 839, Nocturnal = 840, Wheel = 848;

  inline bool card( uint32_t id ) { return id >= 4401 && id <= 4424; }
  inline bool deck( uint32_t id ) { return card( id ) || ( id >= 3590 && id <= 3593 ); }

  inline int slot( Entity::Player& player, uint16_t first )
  {
    for( int i = 0; i < 6; ++i )
      if( player.hasStatusEffect( first + i ) ) return i;
    return -1;
  }

  // The client has four groups of six actions, in the same order as the status rows.
  inline uint32_t resolve( Entity::Player& player, uint32_t button )
  {
    const bool held = button == 3592;
    const int index = slot( player, held ? Held : Drawn );
    if( index < 0 ) return button;
    return 4401 + index + ( held ? 12 : 0 ) + ( player.hasStatusEffect( Expanded ) ? 6 : 0 );
  }

  inline bool ally( Entity::Player& player, Entity::Chara& member )
  {
    return member.isAlive() && ( &member == &player || ( member.isPlayer() && player.getPartyId() &&
      member.getAsPlayer()->getPartyId() == player.getPartyId() && player.canResolveAction( member ) &&
      member.getTerritoryId() == player.getTerritoryId() && member.getBoundEncounterId() == player.getBoundEncounterId() ) );
  }

  template< typename F >
  void party( Entity::Player& player, Entity::Chara& origin, float radius, F visit )
  {
    for( const auto& actor : player.getActionTargets( true ) )
      if( auto member = actor->getAsChara(); member && ally( player, *member ) &&
          Common::Util::distance( member->getPos(), origin.getPos() ) <= radius )
        visit( member );
  }

  inline bool canUse( Entity::Player& player, uint32_t id, const Entity::CharaPtr& target )
  {
    if( id == 3604 || id == 3605 )
      return !player.isInCombat() || !( player.hasStatusEffect( Diurnal ) || player.hasStatusEffect( Nocturnal ) );
    if( id == 3613 ) return player.hasStatusEffect( Diurnal ) || player.hasStatusEffect( Nocturnal );
    if( !deck( id ) ) return true;
    if( player.getClass() != Common::ClassJob::Astrologian ) return false;
    if( card( id ) )
      return player.getEffectiveLevel() >= ( id >= 4413 ? 40 : 30 ) &&
        resolve( player, id >= 4413 ? 3592 : 3590 ) == id && target && ally( player, *target ) &&
        Common::Util::distance( player.getPos(), target->getPos() ) <= 30.f;
    if( id == 3590 ) return slot( player, Drawn ) < 0 && !player.getRecastGroup( 2 );
    if( id == 3592 && player.getRecastGroup( 3 ) > 0.f ) return false;
    return slot( player, Drawn ) >= 0 && ( id != 3592 || slot( player, Held ) < 0 );
  }

  inline void play( Entity::Player& player, uint32_t id, Entity::CharaPtr target, ActionResultBuilder& results )
  {
    if( !canUse( player, id, target ) ) return;
    if( !card( id ) )
    {
      const auto old = slot( player, Drawn );
      if( id != 3590 ) player.removeSingleStatusEffectById( Drawn + old );
      if( id == 3591 )
      {
        player.removeStatusEffectById( { Enhanced, Expanded, Extended } );
        results.applyStatusEffectSelf( old < 2 ? Enhanced : old < 4 ? Extended : Expanded, 0, 0, {}, 32773, true );
      }
      else if( id == 3592 )
        results.applyStatusEffectSelf( Held + old, 0, 0, {}, 32773, true );
      else
      {
        auto& rng = Common::Service< Common::Random::RNGMgr >::ref();
        int index = rng.getRandGenerator< int >( 0, old < 0 ? 5 : 4 ).next();
        if( old >= 0 && index >= old ) ++index;
        results.applyStatusEffectSelf( Drawn + index, 15000, 0, {}, Arcanist::buff, true );
      }
      // Redraw replaces a card without spending Draw.
      if( id == 3591 || id == 3592 )
      {
        player.setRecastGroup( 2, 30.f );
        Network::Util::Packet::sendRecastGroups( player );
      }
      results.sendActionResults( { player.getAsChara() } );
      return;
    }

    const int index = ( id - 4401 ) % 6;
    const bool expanded = player.hasStatusEffect( Expanded );
    const int scale = expanded ? 50 : player.hasStatusEffect( Enhanced ) ? 150 : 100;
    const int duration = ( index < 3 ? 30000 : index == 3 ? 20000 : 15000 ) *
                         ( player.hasStatusEffect( Extended ) ? 2 : 1 );
    const int base[] = { 10, 10, 10, 20, 50, 30 };
    const int strength = base[ index ] * scale / 100;
    std::vector< StatusModifier > mods;
    if( index == 0 ) mods.push_back( { ParamModifier::DamageDealtPercent, strength } );
    if( index == 1 ) mods.push_back( { ParamModifier::DamageTakenPercent, -strength } );
    if( index == 4 ) mods.push_back( { ParamModifier::Refresh, strength } );
    if( index == 5 ) mods.push_back( { ParamModifier::TpRefresh, strength } );
    std::vector< Entity::CharaPtr > recipients{ target };
    if( expanded )
      party( player, *target, 15.f, [&]( auto member ) { if( member != target ) recipients.push_back( member ); } );
    for( auto& member : recipients )
    {
      member->removeStatusEffectById( { 829, 830, 831, 832, 833, 834 } );
      results.applyStatusEffect( member, 829 + index, duration, strength, mods, Arcanist::buff, false, true );
    }
    player.removeSingleStatusEffectById( ( id >= 4413 ? Held : Drawn ) + index );
    player.removeStatusEffectById( { Enhanced, Expanded, Extended } );
    // Held cards start Spread's cooldown in the status removal hook, including manual discard.
    if( id < 4413 )
    {
      player.setRecastGroup( 2, 30.f );
      Network::Util::Packet::sendRecastGroups( player );
    }
    results.sendActionResults( recipients );
  }

  inline void extend( Entity::Player& caster, Entity::Chara& member, uint32_t ms )
  {
    bool changed = false;
    for( const auto& [ slot, effect ] : member.getStatusEffectMap() )
    {
      const auto id = effect->getId();
      if( !( effect->getFlag() & 1 ) || !effect->getDuration() || effect->getSrcActorId() != caster.getId() ||
          id == Wheel || id == 849 || ( id >= Drawn && id < Drawn + 6 ) ) continue;
      if( auto left = Arcanist::remaining( *effect ) )
      {
        effect->refresh( left + ms );
        changed = true;
      }
    }
    if( changed ) member.sendStatusEffectUpdate();
  }

  inline void pulse( Entity::Player& player )
  {
    auto caster = player.getAsChara();
    party( player, player, 6.f, [&]( auto member ) {
      auto& effects = Common::Service< Manager::StatusEffectMgr >::ref();
      for( uint16_t id : { 849, 956 } )
      {
        const auto duration = id == 849 ? 3200 : 15000;
        if( auto old = member->getStatusEffectById( id ) ) old->refresh( duration );
        else
        {
          const StatusModifier mod = id == 849 ? StatusModifier{ ParamModifier::DamageTakenPercent, -10 } :
                                                 StatusModifier{ ParamModifier::TickHeal, 150 };
          effects.applyStatusEffect( caster, member, id, duration, 0, { mod }, Arcanist::buff, false );
        }
      }
    } );
  }

  inline void healed( const Entity::CharaPtr& caster, const Entity::CharaPtr& target, uint32_t spell, uint32_t amount )
  {
    if( spell == 3595 || spell == 3601 )
    {
      const bool single = spell == 3595;
      if( caster->hasStatusEffect( Nocturnal ) )
        Arcanist::shield( caster, target, amount * ( single ? 130 : 120 ) / 100, 30000, 837 );
      else if( caster->hasStatusEffect( Diurnal ) )
      {
        const auto id = single ? 835 : 836;
        target->removeSingleStatusEffectById( id );
        Common::Service< Manager::StatusEffectMgr >::ref().applyStatusEffect(
          caster, target, id, single ? 18000 : 30000, 0, { { ParamModifier::TickHeal, single ? 140 : 40 } }, Arcanist::buff, false );
      }
    }
    if( ( spell == 3594 || spell == 3595 || spell == 3610 ) && caster->hasStatusEffect( 845 ) &&
        ally( *caster->getAsPlayer(), *target ) )
      party( *caster->getAsPlayer(), *caster, 30.f, [&]( auto member ) {
        if( Arcanist::owned( *caster, *member, 846 ) ) member->heal( amount * 40 / 100 );
      } );
  }
}
