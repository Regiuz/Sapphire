#include "HardTrial.h"
#include "Actor/Player.h"
#include "Actor/AreaObject.h"
#include "StatusEffect/StatusEffect.h"
#include "Action/Action.h"
#include "xiv_offline/OfflineParty.h"
#include <algorithm>
#include <cmath>

namespace Sapphire::World::Encounter
{
  struct HardTrial::Lightning
  {
    struct Orb
    {
      std::shared_ptr< Entity::AreaObject > marker;
      uint64_t expires;
    };
    std::vector< Orb > orbs;
    std::map< uint32_t, unsigned > charges;
    Player captive, rescuer, runner, partner;
    Action::ActionPtr storm;
    uint64_t strike{}, release{}, tetherEnd{};
  };

  void HardTrial::clearRamuh()
  {
    for( auto& orb : lightning->orbs )
      fight.m_pTeri->removeActor( orb.marker );
    lightning->orbs.clear();
  }

  void HardTrial::ramuh()
  {
    if( !lightning )
      lightning = std::make_shared< Lightning >();
    auto& s = *lightning;
    const auto center = fight.getArenaCenter();
    auto present = [&]( const Player& p ) { return std::find( party.begin(), party.end(), p ) != party.end(); };
    auto volunteer = [&]( const Player& except ) {
      Player other, tank;
      for( auto& p : party )
      {
        if( p == except || p == s.runner || ( s.captive && except != s.captive && p == s.rescuer ) ||
            fight.isCaptive( *p ) || p->hasStatusEffect( 516 ) )
          continue;
        if( p == boss->hateListGetHighest() )
          tank = p;
        else if( OfflineParty::isCompanion( p->getId() ) )
          return p;
        else
          other = p;
      }
      return other ? other : tank;
    };
    if( !s.captive && party.size() >= ( s.runner ? 3u : 2u ) &&
        ( pending.count( 2280 ) || !fight.m_completedWaves || finished( 2279 ) ) &&
        resolved( 2280, 45400, 41700 ) )
    {
      for( size_t i = 0; i < party.size(); ++i )
      {
        s.captive = party[ ( count( 2280 ) + 1 + i ) % party.size() ];
        if( s.captive != boss->hateListGetHighest() && s.captive != s.runner )
          break;
      }
      s.rescuer = volunteer( s.captive );
      if( !s.rescuer )
      {
        s.captive.reset();
        return;
      }
      record( 2280 );
      status( s.captive, 516, 12500, true );
      if( auto cast = s.captive->getCurrentAction() ) cast->interrupt();
      s.strike = now + 5200;
      s.release = now + 12500;
      notice( "Chaotic Strike! " + s.rescuer->getName() + " must bring lightning to " + s.captive->getName() + "." );
    }
    if( s.captive && present( s.captive ) && now < s.release && !s.captive->hasStatusEffect( 516 ) )
    {
      record( 516 );
      s.captive.reset();
    }
    if( s.captive && ( !present( s.captive ) || now >= s.release ) )
    {
      remove( s.captive, 516 );
      s.captive.reset();
    }
    if( s.captive )
    {
      if( !present( s.rescuer ) ) s.rescuer = volunteer( s.captive );
      if( s.rescuer )
      {
        seek( s.captive->getPos(), 2.4f, s.rescuer->getId() );
        if( now >= s.strike )
        {
          auto pos = s.rescuer->getPos();
          for( const auto& player : party )
            if( distance( pos, player->getPos() ) < 5.f )
              hit( player, player->hasStatusEffect( 517 ) ? 0u : static_cast< uint32_t >( 75 + 15 * s.orbs.size() ) );
          if( distance( s.captive->getPos(), pos ) < 5.f )
          {
            remove( s.captive, 516 );
            s.captive.reset();
            record( 516 ); // A lightning overlap released Chaos before its timeout.
          }
          s.strike = now + 3500;
        }
      }
    }
    // Orbs belong to a completed Thunderstorm cast, not a free-running timer.
    if( s.storm && boss->getCurrentAction() != s.storm )
    {
      auto cast = s.storm;
      s.storm.reset();
      if( cast->isInterrupted() || cast->getCastTimeRest() )
        timers[ 2276 ] = now + 2000;
      else
      {
        const auto angle = count( 512 ) * 0.65f;
        for( int i = 0; i < 6; ++i )
        {
          auto a = angle + i * 1.04719755f;
          auto pos = center + Point{ 10.f * std::sin( a ), 0, 10.f * std::cos( a ) };
          auto marker = std::make_shared< Entity::AreaObject >( fight.m_pTeri->getNextActorId(), 0, 0, 196, 1.5f, boss, pos );
          fight.m_pTeri->pushActor( marker );
          s.orbs.push_back( { marker, now + 17000 } );
        }
        record( 512 );
      }
    }
    // Thunderstorm is a self-cast warning. Ramuh's field actors deliver
    // the individual circles. Grey Arbiters use Thunderbolt instead.
    if( !pending.count( 2280 ) && castDue( boss, 2276, 4200, 21700 ) )
    {
      s.storm = boss->getCurrentAction();
      // Actual 3.3 openings start two primary fields and three smaller
      // fields on the same beat, on distinct party targets where available.
      const auto first = count( 2276 ) * 3;
      for( size_t i = 0; i < std::min< size_t >( 5, party.size() ); ++i )
      {
        const auto& target = party[ ( first + i ) % party.size() ];
        circle( i < 2 ? 2277 : 2278, target->getPos(), i < 2 ? 140 : 95 );
      }
      record( 2276 );
    }
    // Rolling Thunder enters the rotation after Judgment Bolt.
    if( finished( 2279 ) )
      timers.try_emplace( 2281, now + 18500 );
    if( finished( 2279 ) && !s.runner && party.size() >= ( s.captive ? 3u : 2u ) && resolved( 2281, 0, 49000 ) )
    {
      for( size_t i = 0; i < party.size(); ++i )
      {
        s.partner = party[ ( count( 2281 ) + i ) % party.size() ];
        if( s.partner != s.captive && ( !s.captive || s.partner != s.rescuer || party.size() == 3 ) )
          break;
      }
      s.runner = volunteer( s.partner );
      if( s.runner )
      {
        record( 2281 );
        status( s.runner, 514, 19000 );
        status( s.partner, 514, 19000 );
        s.tetherEnd = now + 19000;
        notice( "Rolling Thunder links " + s.partner->getName() + " and " + s.runner->getName() +
                ". Either player can collect three orbs to break the link." );
      }
    }

    bool broken = false;
    for( auto it = s.orbs.begin(); it != s.orbs.end(); )
    {
      bool consumed = now >= it->expires;
      if( !consumed )
        for( auto& p : party )
          if( distance( p->getPos(), it->marker->getPos() ) <= 1.8f )
          {
            consumed = true;
            auto& charges = s.charges[p->getId()];
            if( !p->hasStatusEffect( 512 ) ) charges = 0;
            if( ++charges >= 3 )
            {
              broken |= p == s.runner || p == s.partner;
              remove( p, 512 );
              status( p, 517, 14000 );
              record( 517 );
              charges = 0;
            }
            else
            {
              remove( p, 512 );
              status( p, 512, 20000 );
              if( auto mark = p->getStatusEffectById( 512 ) ) mark->setParam( charges );
            }
            break;
          }
      if( consumed )
      {
        fight.m_pTeri->removeActor( it->marker );
        it = s.orbs.erase( it );
      }
      else ++it;
    }
    if( s.runner && ( broken || now >= s.tetherEnd || !present( s.runner ) || !present( s.partner ) ) )
    {
      remove( s.partner, 514 );
      remove( s.runner, 514 );
      if( broken ) record( 514 );
      s.runner.reset();
      s.partner.reset();
    }
    if( s.runner && !s.orbs.empty() )
    {
      auto nearest = std::min_element( s.orbs.begin(), s.orbs.end(), [&]( const auto& a, const auto& b ){
        return distance( a.marker->getPos(), s.runner->getPos() ) < distance( b.marker->getPos(), s.runner->getPos() );
      } );
      seek( nearest->marker->getPos(), 1.3f, s.runner->getId() );
    }
  }
}
