#include "HardTrial.h"
#include "Actor/EventObject.h"
#include "Actor/Player.h"
#include "Action/Action.h"
#include <array>
#include <cmath>

namespace Sapphire::World::Encounter
{
  struct HardTrial::Wind
  {
    struct Pillar
    {
      Entity::EventObjectPtr stone, collision;
      unsigned layers{ 3 };
    };
    std::array< Pillar, 4 > pillars;
    Point source{};
  };

  uint16_t HardTrial::aerialBlastPotency( uint16_t base ) const
  {
    unsigned lost = 0;
    if( wind )
      for( const auto& rock : wind->pillars )
        lost += 3 - rock.layers;
    // Snapshot the damage to the stone at cast start. The interpolation
    // between intact cover and double damage is an estimate.
    return static_cast< uint16_t >( base + base * lost / 12 );
  }

  void HardTrial::clearGaruda()
  {
    for( auto& rock : wind->pillars )
      if( !rock.layers )
      {
        if( rock.stone ) rock.stone->setHidden( false );
        if( rock.collision ) rock.collision->setHidden( false );
      }
  }

  void HardTrial::strikePillar( Point pos, float range )
  {
    Wind::Pillar* nearest = nullptr;
    for( auto& rock : wind->pillars )
    {
      if( !rock.stone || !rock.layers ) continue;
      const auto dist = distance( pos, rock.stone->getPos() );
      if( dist < range )
      {
        range = dist;
        nearest = &rock;
      }
    }
    if( nearest && --nearest->layers == 0 )
    {
      nearest->stone->setHidden( true );
      if( nearest->collision ) nearest->collision->setHidden( true );
      notice( "A stone pillar has crumbled!" );
    }
  }

  void HardTrial::garuda()
  {
    if( !wind )
    {
      wind = std::make_shared< Wind >();
      const std::string name = "sgbg_r1fa_a_rockcol";
      auto instance = fight.m_pTeri->getAsInstanceContent();
      unsigned i = 0;
      for( auto& rock : wind->pillars )
      {
        rock.stone = instance->getEObjByName( i ? name + "_" + std::to_string( i ) : name );
        rock.collision = instance->getEObjByName( name + "_" + std::to_string( i + 4 ) );
        ++i;
      }
    }
    auto& w = *wind;
    const auto center = fight.getArenaCenter();
    // Plumes erode the closest pillar. Friction splashes onto nearby stone.
    if( due( 1647, 4500, 4300 ) )
    {
      for( auto layout : { 4261625, 4261626, 72000601, 72000602, 72000603, 72000604 } )
      {
        auto plume = fight.getBNpc( layout );
        if( !plume || !plume->isAlive() )
          continue;
        strikePillar( plume->getPos(), 60.f );
      }
    }
    const bool singing = pending.count( 1390 ) != 0;
    const bool opening = boss->getHpPercent() <= 90 && boss->getHpPercent() > 50;
    const bool impact = ( singing || ( opening && !finished( 1385 ) ) ) && resolved( 1390, 0, 23500 );
    if( !singing && pending.count( 1390 ) )
    {
      // North, then the opposite side on a repeat. Snapshot the new origin
      // before computing the cover ray for each companion.
      const float side = count( 1390 ) % 2 ? 1.f : -1.f;
      w.source = center + Point{ 0.f, 0.f, side * 18.f };
      boss->setRot( side < 0.f ? 0.f : 3.14159265f );
      boss->warpTo( w.source );
      notice( "Mistral Song! Take cover behind a pillar." );
    }
    if( impact )
      record( 1390 );
    if( impact || pending.count( 1390 ) )
    {
      for( const auto& player : party )
      {
        bool covered = false;
        float best = 100.f;
        Point shelter{};
        auto p = player->getPos();
        auto ray = p - w.source;
        float length = distance( p, w.source );
        for( const auto& rock : w.pillars )
        {
          if( !rock.stone || !rock.layers ) continue;
          auto r = rock.stone->getPos();
          auto d = r - w.source;
          auto t = ( d.x * ray.x + d.z * ray.z ) / std::max( 0.01f, length * length );
          if( t > 0 && t < 1 && distance( w.source + ray * t, r ) < 2.4f )
            covered = true;
          auto dest = r + d * ( 3.f / std::max( 1.f, distance( r, w.source ) ) );
          dest.y = center.y;
          if( distance( dest, p ) < best )
          {
            best = distance( dest, p );
            shelter = dest;
          }
        }
        if( covered ) continue;
        if( impact ) hit( player, 385 );
        else if( best < 100.f ) seek( shelter, 1.6f, player->getId() );
      }
    }
    if( !finished( 1385 ) )
      return;
    timers.try_emplace( 1387, now + 2500 );
    timers.try_emplace( 1386, now + 1500 );
    const float eye = boss->getHpPercent() < 25 ? 10.f : 15.f;
    if( !pending.count( 1390 ) ) seek( center, eye - 1.f );
    if( due( 1387, 0, 2500 ) )
      for( const auto& player : party )
        if( distance( center, player->getPos() ) > eye )
          hit( player, 145 );
    if( due( 1386, 0, 7400 ) )
    {
      const float startAngle = count( 1386 ) * 0.21f;
      for( int i = 0; i < 4; ++i )
      {
        float a = startAngle + 1.5707963f * i;
        circle( 1386, center + Point{ eye * std::sin( a ), 0, eye * std::cos( a ) }, 115 );
      }
    }
  }
}
