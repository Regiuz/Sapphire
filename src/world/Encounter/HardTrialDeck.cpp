#include "HardTrial.h"
#include "Actor/Player.h"
#include "Manager/ActionMgr.h"
#include "xiv_offline/OfflineParty.h"
#include <algorithm>
#include <cmath>

namespace Sapphire::World::Encounter
{
  namespace
  {
    // Wave 2 owns the first four spumes; wave 3 reuses the later layouts.
    constexpr uint32_t spumeLayouts[] = {
      4600453, 72001701, 72001702, 72001703,
      72001704, 72001705, 72001706, 72001707
    };
    constexpr uint32_t spumeAction = 1871;
    constexpr uint32_t spumeFirstMs = 5000;
    constexpr uint32_t spumePeriodMs = 40000;
    constexpr uint32_t spumeStaggerMs = 5500;
    constexpr uint64_t converterRecoverMs = 5000;
  }

  struct HardTrial::Deck
  {
    struct Spume
    {
      uint64_t nextAt{};
      unsigned slot{};
    };
    uint64_t slamAt{}, diveAt{}, tideAt{}, nextCycleAt{}, recoverAt{};
    bool inConverter{};
    float side{}, lane{};
    Point tide{};
    uint64_t crossingAt{};
    uint32_t heldFlags{};
    std::map< uint32_t, Spume > spumes;
    uint32_t spumeSlots{};
    uint64_t spumeTick{};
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
    const uint64_t spumeDelta = d.spumeTick ? now - d.spumeTick : 0;
    d.spumeTick = now;
    const bool deckLocked = !count( 1860 ) || deckMoving();
    if( deckLocked )
      for( auto& entry : d.spumes )
        entry.second.nextAt += spumeDelta;
    // Splash is native, self-targeted raidwide damage. Each live spume keeps
    // its own clock; slot offsets avoid every add firing on the same tick.
    for( const auto layout : spumeLayouts )
    {
      auto spume = fight.getBNpc( layout );
      auto it = d.spumes.find( layout );
      if( !spume || !spume->isAlive() )
      {
        if( it != d.spumes.end() )
        {
          d.spumeSlots &= ~( 1u << it->second.slot );
          d.spumes.erase( it );
        }
        continue;
      }
      if( it == d.spumes.end() )
      {
        unsigned slot = 0;
        while( slot < 8 && ( d.spumeSlots & ( 1u << slot ) ) )
          ++slot;
        if( slot >= 8 )
          slot = static_cast< unsigned >( d.spumes.size() ) % 8;
        d.spumeSlots |= 1u << slot;
        it = d.spumes.emplace( layout, Deck::Spume{
          now + spumeFirstMs + slot * spumeStaggerMs, slot } ).first;
      }
      if( deckLocked || now < it->second.nextAt || spume->getCurrentAction() )
        continue;
      if( Common::Service< Manager::ActionMgr >::ref().handleTargetedAction(
            *spume, spumeAction, spume->getId(), 0, 324 ) )
      {
        record( spumeAction );
        it->second.nextAt = now + spumePeriodMs;
      }
      else
        it->second.nextAt = now + 200;
    }
    if( boss->getInvincibilityType() == Common::InvincibilityIgnoreDamage )
    {
      // The converter phase supersedes any outstanding deck warnings.
      if( d.crossingAt || d.diveAt ) surface( d.side );
      clearDeck();
      d.slamAt = d.tideAt = d.diveAt = d.crossingAt = 0;
      d.inConverter = true;
      return;
    }
    if( d.inConverter )
    {
      d.inConverter = false;
      d.recoverAt = now + converterRecoverMs;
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
    if( !firstSlamHit && !d.slamAt && !d.diveAt && now >= d.recoverAt &&
        ( crossed || now >= start + 25000 ) )
    {
      d.side = -1.f;
      hold();
      surface( d.side );
      d.slamAt = now + 3800;
      notice( d.side > 0 ? "Body Slam from the east! Move west!" : "Body Slam from the west! Move east!" );
    }
    if( firstSlamHit && !deckMoving() && now >= d.recoverAt && timers.count( 1859 ) && due( 1859, 0, 33100 ) )
    {
      const auto first = count( 1859 );
      for( unsigned i = 0; i < std::min< size_t >( 2, party.size() ); ++i )
        circle( 1859, party[ ( first + i ) % party.size() ]->getPos(), 100 );
    }
    if( firstSlamHit && !deckMoving() && now >= d.recoverAt )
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
        // Both 3.3 samples show paired spouts 11.3 s after Dread Tide.
        if( circle( 1877, d.tide, 270 ) )
          timers.try_emplace( 1859, now + 11300 );
        d.tideAt = 0;
      }
    }
    if( firstSlamHit && !d.slamAt && !d.diveAt &&
        !d.tideAt && !boss->getCurrentAction() && now >= d.recoverAt &&
        d.nextCycleAt && now >= d.nextCycleAt )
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
