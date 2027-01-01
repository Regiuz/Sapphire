#include "HardTrial.h"
#include "Actor/Player.h"
#include "Action/Action.h"
#include <algorithm>
#include "StatusEffect/StatusEffect.h"
#include "xiv_offline/OfflineParty.h"
#include <cmath>

namespace Sapphire::World::Encounter
{
  struct HardTrial::Ice
  {
    bool staff{}, drawn{};
    unsigned dreams{}, icicle{};
    uint64_t nextIcicle{};
    bool sequence{}, dreamDue{}, postDust{};
    uint64_t thaw{}, nextSlide{}, switchAt{};
    std::map< uint32_t, Point > last;
    struct Prison { Player captive; Enemy boulder; };
    std::map< uint32_t, Prison > prisons; // one independently breakable actor per slot
  };

  HardTrial::Enemy HardTrial::boulderFor( const Entity::Chara& actor ) const
  {
    if( !ice ) return nullptr;
    for( const auto& [ layout, prison ] : ice->prisons )
      if( prison.captive.get() == &actor && prison.boulder->isAlive() )
        return prison.boulder;
    return nullptr;
  }

  bool HardTrial::frozen( const Entity::Chara& actor ) const
  {
    return boulderFor( actor ) != nullptr;
  }

  void HardTrial::clearIce()
  {
    for( const auto& [ layout, prison ] : ice->prisons )
      remove( prison.captive, 487 );
    ice->prisons.clear();
    // Encounter cleanup removes the supporting actors together with their hate lists.
  }

  bool HardTrial::shivaAllows( uint32_t action ) const
  {
    if( !ice || !ice->drawn )
      return action == 2466;
    if( action == 2454 || action == 2465 || action == 2464 )
      return !ice->staff;
    if( action == 2460 )
      return ice->staff;
    return true;
  }

  void HardTrial::shiva()
  {
    if( !ice )
      ice = std::make_shared< Ice >();
    auto& s = *ice;
    // The four soldiers precede Diamond Dust. Do not start a weapon or ice
    // pattern while the mandatory transition is waiting for the cast slot.
    if( fight.m_completedWaves && !finished( 2466 ) )
      return;
    if( finished( 2466 ) )
    {
      if( !s.postDust )
      {
        // Diamond Dust ends the current weapon cycle. Give the party the
        // unarmed recovery window before the next staff and Hailstorm.
        s.drawn = s.staff = false;
        s.switchAt = now + 32100;
        remove( boss, 526 );
        remove( boss, 527 );
        boss->setCombatProfile( 2458, 5.f, 3000, 417 );
        // Replace any pre-Dust Hailstorm lockout with the new rotation.
        s.dreamDue = true;
        timers[ 2461 ] = now + 13300;
        timers[ 2462 ] = now + 19500;
        timers[ 2457 ] = now + 65500;
        s.postDust = true;
      }
      if( !s.sequence && !s.dreamDue && resolved( 2457, 0, 52000 ) )
      {
        record( 2457 );
        notice( "Permafrost! Stop moving to avoid sliding." );
        s.thaw = now + 6000;
        s.dreamDue = true;
        timers[ 2461 ] = now + 4200;
        for( const auto& player : party )
        {
          status( player, 604, 6000 );
          status( player, 605, 6000 );
        }
        s.last.clear();
      }
    }
    // Keep a single auto-attack clock, including the brief unarmed transition.
    const auto equip = [&]( uint32_t id ) {
      boss->setCombatProfile( id, 5.f, 3000, static_cast< uint16_t >( 417 + s.dreams * 41 ) );
    };
    // Start unarmed. The first staff, sword and Melt were at 14, 45
    // and 62 seconds. Keep the weapon and its swing row in sync.
    if( !s.switchAt )
      s.switchAt = start + 14000;
    if( now >= s.switchAt && !boss->getCurrentAction() )
    {
      const auto action = !s.drawn ? 2453u : s.staff ? 2451u : 2452u;
      if( !signal( boss, action, boss ) )
        return;
      remove( boss, 526 );
      remove( boss, 527 );
      s.staff = action == 2453;
      s.drawn = action != 2452;
      if( s.drawn )
        status( boss, s.staff ? 527 : 526, 0 );
      equip( !s.drawn ? 2458 : s.staff ? 2459 : 2463 );
      record( action );
      s.switchAt = now + ( s.staff ? 30600 : s.drawn ? 17100 : 12300 );
      if( s.staff )
        timers[ 2455 ] = now + 5000;
    }
    if( s.dreamDue && resolved( 2461, 0, 0 ) )
    {
      s.dreamDue = false;
      s.dreams = std::min( s.dreams + 1, 16u );
      equip( boss->getAutoAttackId() );
      status( boss, 443, 0 );
      if( auto buff = boss->getStatusEffectById( 443 ) )
        buff->setParam( s.dreams );
      record( 2461 );
    }
    // Do not overlap a spread with forced sliding or the rotating ice fields.
    if( s.staff && s.drawn && !s.sequence && !s.dreamDue && now >= s.thaw &&
        !pending.count( 2457 ) && castDue( boss, 2455, 12000, 38000 ) )
    {
      const auto first = count( 2455 ) * 3;
      for( unsigned i = 0; i < std::min< size_t >( 4, party.size() ); ++i )
        circle( 2456, party[ ( first + i ) % party.size() ]->getPos(), 95 + 9 * s.dreams );
      timers[ 2457 ] = std::max( timers[ 2457 ], now + 3500 );
      if( finished( 2466 ) )
        timers[ 2462 ] = std::max( timers[ 2462 ], now + 3500 );
      record( 2455 );
    }
    // Before Diamond Dust the middle and four spokes leave four escape lanes.
    // Later icicles sweep the perimeter in order, opening the middle first.
    const auto center = fight.getArenaCenter();
    if( !finished( 2466 ) || ( !s.sequence && s.icicle == 9 ) )
    {
      // Only the opening volley after Diamond Dust rotates. The later
      // five-circle volleys follow Permafrost approximately 52s apart.
      if( due( 2462, 34600, finished( 2466 ) ? 52000 : 0 ) )
      {
        const float offset = ( count( 2462 ) / 5 % 2 ) * 0.7853982f;
        circle( 2462, center, 110 );
        for( unsigned i = 0; i < 4; ++i )
        {
          const auto angle = offset + i * 1.5707963f;
          circle( 2462, center + Point{ 14.f * std::sin( angle ), 0, 14.f * std::cos( angle ) }, 110 );
        }
      }
    }
    else
    {
      if( !s.sequence && !s.dreamDue && !pending.count( 2457 ) && now >= s.thaw &&
          due( 2462, 0, 58500 ) )
      {
        s.sequence = true;
        s.icicle = 0;
        s.nextIcicle = now;
      }
      if( s.sequence && now >= s.nextIcicle )
      {
        const auto angle = s.icicle * 0.7853982f;
        const auto pos = s.icicle ? center + Point{ 14.f * std::sin( angle ), 0, 14.f * std::cos( angle ) } : center;
        if( circle( 2462, pos, 110 + 11 * s.dreams ) )
        {
          s.nextIcicle = now + 500;
          s.sequence = ++s.icicle < 9;
          if( !s.sequence )
            timers[ 2457 ] = std::max( timers[ 2457 ], now + 5000 );
        }
      }
    }
    if( !finished( 2466 ) )
      return;

    for( auto it = s.prisons.begin(); it != s.prisons.end(); )
    {
      auto& prison = it->second;
      const auto& player = prison.captive;
      const bool present = std::find( party.begin(), party.end(), player ) != party.end();
      if( present && prison.boulder->isAlive() && fight.getBNpc( it->first ) == prison.boulder )
      {
        ++it;
        continue;
      }
      remove( player, 487 );
      s.last.erase( player->getId() );
      vanish( prison.boulder );
      it = s.prisons.erase( it );
    }

    auto imprison = [&]( const Player& player, Point at ) {
      uint32_t layout = 72002410;
      while( layout <= 72002417 && s.prisons.count( layout ) )
        ++layout;
      if( layout > 72002417 )
        return;
      // Anchor slightly inside the wall so melee rescuers need not touch it.
      auto pos = center + ( at - center ) * ( 16.f / distance( center, at ) );
      pos.y = center.y;
      auto boulder = fight.spawnParticipant( layout, 0, 0, 0, &pos );
      if( !boulder )
        return;
      s.prisons.emplace( layout, Ice::Prison{ player, boulder } );
      if( auto cast = player->getCurrentAction() )
        cast->interrupt();
      if( OfflineParty::isCompanion( player->getId() ) )
        OfflineParty::displace( *player, pos, true );
      else
        player->setPos( pos, true, true );
      status( player, 487, 0, true );
      status( player, 202, 15000 );
      if( auto vuln = player->getStatusEffectById( 202 ); vuln && vuln->getSrcActorId() == boss->getId() )
        vuln->setModifier( Common::ParamModifier::DamageTakenPercent, 10 );
      record( 487 );
      notice( "Break the ice boulder to free " + player->getName() + "!" );
    };
    seek( center, 16.f );
    for( const auto& player : party )
      if( !frozen( *player ) && distance( center, player->getPos() ) >= 19.f )
        imprison( player, player->getPos() );
    if( now < s.thaw && now >= s.nextSlide )
    {
      s.nextSlide = now + 650;
      for( const auto& player : party )
      {
        if( frozen( *player ) ) continue;
        auto pos = player->getPos();
        auto& last = s.last.try_emplace( player->getId(), pos ).first->second;
        const auto length = distance( pos, last );
        if( length > 0.25f && length < 7.f )
        {
          auto next = pos + ( pos - last ) * ( 2.8f / length );
          next.y = pos.y;
          if( distance( next, fight.getArenaCenter() ) < 19.f )
          {
            if( OfflineParty::isCompanion( player->getId() ) )
              OfflineParty::displace( *player, next );
            else
              player->setPos( next, true, true );
            pos = next;
          }
          else
            imprison( player, next );
        }
        last = pos;
      }
    }
    if( now < s.thaw )
    {
      if( due( 605, 0, 3000 ) )
        for( const auto& player : party )
          hit( player, 65 );
    }
  }
}
