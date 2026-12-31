#include "HardTrial.h"
#include "Actor/Player.h"
#include "xiv_offline/OfflineParty.h"
#include <algorithm>
#include <cmath>

namespace Sapphire::World::Encounter
{
  struct HardTrial::Deck
  {
    uint64_t slamAt{}, diveAt{}, tideAt{}, nextCycleAt{};
    float side{}, lane{};
    Point tide{};
    uint64_t crossingAt{};
    uint32_t heldFlags{};
  };

  bool HardTrial::deckMoving() const
  {
    return deck && ( deck->slamAt || deck->diveAt || deck->crossingAt );
  }

  void HardTrial::clearDeck()
  {
    if( deck->heldFlags )
      boss->removeFlag( deck->heldFlags );
    deck->heldFlags = 0;
  }

  void HardTrial::leviathan()
  {
    if( !deck )
    {
      deck = std::make_shared< Deck >();
      status( boss, 478, 0 );
      if( auto tail = fight.getBNpc( 4600281 ) )
        status( tail, 477, 0 );
    }
    auto& d = *deck;
    auto surface = [&]( float side ) {
      boss->setRot( side < 0.f ? 1.5707963f : -1.5707963f );
      boss->warpTo( { side * 10.f, 0.f, -11.f } );
      if( auto tail = fight.getBNpc( 4600281 ); tail && tail->isAlive() )
      {
        tail->setRot( -boss->getRot() );
        tail->warpTo( { -side * 10.f, 0.f, 11.f } );
      }
    };
    auto hold = [&] {
      const auto flags = Entity::AutoAttackDisabled | Entity::TurningDisabled;
      d.heldFlags |= flags & ~boss->getFlags();
      boss->setFlag( flags );
    };
    if( boss->getInvincibilityType() == Common::InvincibilityIgnoreDamage )
    {
      // The converter phase supersedes any outstanding deck warnings.
      if( d.crossingAt || d.diveAt ) surface( d.side );
      clearDeck();
      d.slamAt = d.tideAt = d.diveAt = d.crossingAt = 0;
      return;
    }
    if( d.crossingAt )
    {
      const float t = std::min( 1.f, ( now - d.crossingAt ) / 1600.f );
      travel( boss, { d.lane, 0.f, -19.f + 38.f * t }, 0.f, now );
      if( t < 1.f ) return;
      d.crossingAt = 0;
      d.side = count( 1860 ) % 2 ? 1.f : -1.f;
      surface( d.side );
      d.slamAt = now + 3800;
      notice( d.side > 0 ? "Body Slam from the east! Move west!" : "Body Slam from the west! Move east!" );
    }
    const bool firstSlamHit = count( 1860 ) > 0;
    const auto maxHp = boss->getMaxHp();
    const bool crossed = maxHp > 0 &&
      static_cast< uint64_t >( boss->getHp() ) * 10 <= static_cast< uint64_t >( maxHp ) * 9;
    if( !firstSlamHit && !d.slamAt && !d.diveAt &&
        ( crossed || now >= start + 25000 ) )
    {
      d.side = -1.f;
      hold();
      surface( d.side );
      d.slamAt = now + 3800;
      notice( d.side > 0 ? "Body Slam from the east! Move west!" : "Body Slam from the west! Move east!" );
    }
    if( firstSlamHit && !deckMoving() && due( 1859, 9000, 15600 ) )
    {
      const auto first = count( 1859 );
      for( unsigned i = 0; i < std::min< size_t >( 3, party.size() ); ++i )
        circle( 1859, party[ ( first + i ) % party.size() ]->getPos(), 100 );
    }
    if( firstSlamHit && !deckMoving() )
    {
      if( auto target = boss->hateListGetHighest(); target && castDue( boss, 1876, 12500, 17500 ) )
      {
        d.tide = target->getPos();
        d.tideAt = now + 2000;
        notice( "Dread Tide is targeting Leviathan's main target!" );
      }
    }
    if( d.tideAt )
    {
      avoid( d.tide, 2.6f );
      if( now >= d.tideAt )
      {
        circle( 1877, d.tide, 270 );
        d.tideAt = 0;
      }
    }
    if( firstSlamHit && !d.slamAt && !d.diveAt &&
        !d.tideAt && !boss->getCurrentAction() && d.nextCycleAt && now >= d.nextCycleAt )
    {
      const auto nextSide = count( 1860 ) % 2 ? 1.f : -1.f;
      d.lane = nextSide * 4.f;
      hold();
      boss->setRot( 0.f );
      boss->warpTo( { d.lane, 0.f, -19.f } );
      d.diveAt = now + 3000;
      d.nextCycleAt = now + 26000;
      notice( d.lane > 0 ? "Spinning Dive down the east lane!" : "Spinning Dive down the west lane!" );
    }
    if( d.diveAt )
    {
      for( const auto& player : party )
      {
        auto safe = player->getPos();
        safe.x = -d.lane;
        seek( safe, 2.f, player->getId() );
      }
      if( now >= d.diveAt && signal( boss, 1861, boss ) )
      {
        record( 1861 );
        for( const auto& player : party )
          if( std::abs( player->getPos().x - d.lane ) < 4.5f )
            hit( player, 295 );
        d.diveAt = 0;
        d.crossingAt = now;
      }
    }
    if( d.slamAt )
    {
      for( const auto& player : party )
      {
        auto safe = player->getPos();
        safe.x = -6.f * d.side;
        seek( safe, 2.f, player->getId() );
      }
      if( now >= d.slamAt && signal( boss, 1860, boss ) )
      {
        const bool first = count( 1860 ) == 0;
        record( 1860 );
        for( const auto& player : party )
        {
          auto pos = player->getPos();
          if( pos.x * d.side > 0.f )
            hit( player, 280 );
          if( !player->isAlive() ) continue;
          pos.x = std::clamp( pos.x + d.side * 6.f, -8.f, 8.f );
          if( OfflineParty::isCompanion( player->getId() ) )
            OfflineParty::displace( *player, pos );
          else
            player->setPos( pos, true, true );
        }
        d.slamAt = 0;
        clearDeck();
        if( first )
          d.nextCycleAt = now + 15000;
      }
    }
  }
}
