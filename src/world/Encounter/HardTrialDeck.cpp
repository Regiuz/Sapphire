#include "HardTrial.h"
#include "Actor/Player.h"
#include "Action/Action.h"
#include "Action/ActionMovement.h"
#include "Session.h"
#include "WorldServer.h"
#include "Manager/ActionMgr.h"
#include "Territory/InstanceContent.h"
#include "Actor/EventObject.h"
#include "xiv_offline/OfflineParty.h"
#include <algorithm>
#include <cmath>

namespace Sapphire::World::Encounter
{
  namespace
  {
    constexpr uint32_t spumeLayouts[] = { 4600453, 72001701, 72001702, 72001703 };
    constexpr uint32_t tailLayout = 4600281;
    constexpr uint32_t submerged = Entity::Invisible | Entity::Untargetable | Entity::AutoAttackDisabled;
    constexpr float east = 1.5707963f;
    constexpr unsigned barrierCost = 30;
    // In the 3.3 Hard duty the live object renders the dome on 4/5
    // and clears it on 6/7, opposite the labels in the shared group.
    constexpr uint8_t barrierRaise = 5, barrierLowered = 6, barrierLower = 7;

    void playDeckState( const InstanceContentPtr& instance, uint32_t base, uint8_t state )
    {
      if( instance )
        if( auto object = instance->getEObjByBaseId( base ) )
          object->setState( state );
    }
  }

  struct HardTrial::Deck
  {
    enum class Phase { Opening, Submerge, Slam, Surface, Fighting, Dive, Crossing, Wave, Return };
    Phase phase = Phase::Opening;
    uint64_t next{}, rotation{}, whip{}, roar{}, nextDive{}, spumesAt{}, recharge{};
    uint64_t ruin{}, storm{}, poolAt{}, fallAt{};
    Point pool{}, fall{};
    float side = -1.f, lane{}, end = -13.f;
    unsigned step{}, spells{}, charge = 100;
    std::set< uint32_t > struck;
    bool converter{}, barrier{}, finalDive{}, alternate{};
    struct Spume
    {
      uint64_t draw{};
      Point pos{};
      bool live{};
    };
    Spume spumes[ 4 ];

    int energyLevel = -1;

    // o1fa's central lamps are a separate shared group from the HUD.
    // The animation rows are contiguous in descending / ascending order.
    void syncCharge( InstanceContent& instance )
    {
      if( instance.getDirectorVar( 0 ) != charge )
        instance.setVar( 0, static_cast< uint8_t >( charge ) );
      const int level = static_cast< int >( std::min( charge / barrierCost, 3u ) );
      if( level == energyLevel ) return;
      if( auto lamps = instance.getEObjByBaseId( 2003496 ) )
      {
        constexpr uint8_t steady[] = { 31, 30, 22, 18 };
        auto state = steady[ level ];
        if( energyLevel == level + 1 )
          state = static_cast< uint8_t >( 40 + 3 - energyLevel );
        else if( energyLevel >= 0 && level == energyLevel + 1 )
          state = static_cast< uint8_t >( 43 + energyLevel );
        lamps->setState( state );
        energyLevel = level;
      }
    }
  };

  bool HardTrial::deckMoving() const
  {
    return deck && deck->phase != Deck::Phase::Fighting;
  }

  bool HardTrial::deckWaveReady() const
  {
    return deck && !deckMoving();
  }

  bool HardTrial::converterReady() const
  {
    return deck && deck->converter && deck->charge >= barrierCost && !deck->barrier;
  }

  void HardTrial::clearDeck()
  {
    if( !deck ) return;
    if( boss )
    {
      if( !boss->isAlive() ) battleTalk( 5204 );
      boss->removeFlag( submerged | Entity::TurningDisabled );
    }
    if( auto tail = fight.getBNpc( tailLayout ) )
    {
      tail->removeFlag( Entity::TurningDisabled );
      tail->setFlag( submerged );
    }
    if( auto instance = fight.m_pTeri->getAsInstanceContent() )
    {
      if( boss && boss->isAlive() && instance->getCurrentBGM() != 203 )
        instance->setCurrentBGM( 203 );
      deck->charge = 100;
      deck->energyLevel = -1;
      deck->syncCharge( *instance );
      playDeckState( instance, 2003498, 6 ); // switch down
      playDeckState( instance, 2003497, barrierLowered );
      playDeckState( instance, 2003503, 3 ); // level sea
    }
    deck.reset();
  }

  void HardTrial::leviathan()
  {
    using Phase = Deck::Phase;
    auto tail = fight.getBNpc( tailLayout );
    if( !tail ) return;
    auto instance = fight.m_pTeri->getAsInstanceContent();
    if( !deck )
    {
      deck = std::make_shared< Deck >();
      if( instance && instance->getCurrentBGM() != 203 )
        instance->setCurrentBGM( 203 );
      battleTalk( 5200 );
      boss->setFlag( Entity::TurningDisabled );
      tail->setFlag( submerged | Entity::TurningDisabled );
      if( instance )
        deck->syncCharge( *instance );
    }
    auto& d = *deck;
    auto& actions = Common::Service< Manager::ActionMgr >::ref();
    auto cast = [&]( const Enemy& from, uint32_t id, const Entity::CharaPtr& target, uint16_t potency ) {
      if( !target || from->getCurrentAction() ||
          !actions.handleTargetedAction( *from, id, target->getId(), 0, potency ) )
        return false;
      record( id );
      return true;
    };
    auto cue = [&]( const Enemy& actor, uint32_t id ) {
      if( !signal( actor, id, actor ) ) return false;
      record( id );
      return true;
    };
    auto relocate = []( const Enemy& actor, Point pos, float rot ) {
      // Never show a warp across the deck. Re-publish at the surfacing point.
      actor->setRot( rot );
      actor->setPos( pos, false );
      actor->removeFlag( Entity::Invisible );
    };
    auto submerge = [&]( Phase next, uint64_t delay ) {
      boss->setFlag( submerged );
      tail->setFlag( submerged );
      boss->setInvincibilityType( Common::InvincibilityIgnoreDamage );
      d.phase = next;
      d.next = now + delay;
    };
    auto displace = [&]( const Player& player, Point pos ) {
      pos.x = std::clamp( pos.x, -9.f, 9.f );
      pos.z = std::clamp( pos.z, -19.f, 19.f );
      // Connected players report the slide to us. Pre-positioning them
      // would send a warp before the forced movement starts.
      if( OfflineParty::isCompanion( player->getId() ) )
      {
        OfflineParty::displace( *player, pos, true, 250 );
        return;
      }
      if( auto cast = player->getCurrentAction() )
        cast->interrupt();
      auto& world = Common::Service< WorldServer >::ref();
      auto session = world.getSession( player->getCharacterId() );
      if( session && session->getZoneConnection() )
      {
        if( auto packet = Action::makeActionMovement( player->getId(), player->getPos(), pos, false ) )
          world.queueForPlayer( player->getCharacterId(), packet );
      }
      else
        player->updateMovementPosition( pos, false );
    };

    // Wavetooth is the southern caster after Tidal Wave. A successful
    // Dreadstorm leaves a hazard even if its owner dies shortly afterwards.
    if( auto add = fight.getBNpc( 4600398 ); add && add->isAlive() )
    {
      auto target = add->hateListGetHighest();
      if( !d.ruin )
      {
        d.ruin = now + 1000;
        d.storm = now + 7000;
      }
      if( now >= d.storm && !add->getCurrentAction() )
      {
        auto victim = party[ count( 1865 ) % party.size() ];
        if( cast( add, 1865, victim, 100 ) )
        {
          d.pool = victim->getPos();
          d.poolAt = now + 3000;
          d.storm = now + 21000;
        }
      }
      else if( now >= d.ruin && cast( add, d.spells % 3 == 1 ? 1875 : 2214, target, 115 ) )
      {
        ++d.spells;
        d.ruin = now + 3300;
      }
    }
    if( d.poolAt && now < d.poolAt + 12000 )
    {
      avoid( d.pool, 6.f );
      if( now >= d.poolAt )
        for( const auto& player : party )
          if( distance( player->getPos(), d.pool ) <= 6.f && !player->hasStatusEffect( 296 ) )
            status( player, 296, 3000, true );
    }
    if( d.fallAt && now <= d.fallAt + 500 )
    {
      avoid( d.fall, 8.f );
      if( now >= d.fallAt )
      {
        for( const auto& player : party )
          if( distance( player->getPos(), d.fall ) <= 8.f )
            status( player, 14, 6000 );
        d.fallAt = 0;
      }
    }

    // One four-corner drain. The 3.3 casts show Aether Draw roughly every
    // six seconds per live spume, followed by one Splash at its destruction.
    if( fight.m_nextWave == 3 && !count( 1872 ) )
    {
      if( !d.spumesAt )
      {
        d.spumesAt = now;
        d.recharge = now + 1000;
        notice( "Gyre spumes are draining the elemental converter!" );
      }
      if( now >= d.recharge && !d.barrier )
      {
        d.charge = std::min( d.charge + 2, 100u );
        d.recharge += 1000;
      }
      const auto before = d.charge;
      bool live = false;
      for( unsigned i = 0; i < 4; ++i )
      {
        auto& slot = d.spumes[ i ];
        auto orb = fight.getBNpc( spumeLayouts[ i ] );
        if( !orb || !orb->isAlive() )
        {
          if( slot.live && circle( 1871, slot.pos, 85 ) )
            slot.live = false;
          continue;
        }
        live = slot.live = true;
        slot.pos = orb->getPos();
        if( !slot.draw ) slot.draw = now + 3200 + 450 * i;
        if( now >= slot.draw && cue( orb, 1870 ) )
        {
          d.charge -= std::min( 8u, d.charge );
          slot.draw = now + 6100;
        }
      }
      if( before >= barrierCost && d.charge < barrierCost )
        notice( "Elemental conversion below 30! Destroy the remaining gyre spumes!" );
      if( d.converter && fight.m_nextSwitch && !d.barrier )
      {
        d.barrier = true;
        d.charge -= barrierCost;
        notice( "The elemental barrier is up!" );
        playDeckState( instance, 2003498, 7 ); // depress the switch
        playDeckState( instance, 2003497, barrierRaise );
      }
      if( instance ) d.syncCharge( *instance );
      // Give a runner at the far rail time to reach the south console
      // even when the last pass is a dive instead of Grand Fall.
      if( d.roar && now >= d.roar + 26500 && count( 1860 ) >= 2 &&
          !live && !d.converter && d.charge >= barrierCost )
      {
        d.converter = true;
        playDeckState( instance, 2003498, 9 );
        notice( "Elemental conversion: " + std::to_string( d.charge ) + "/100. Activate the converter at the south end!" );
      }
    }

    switch( d.phase )
    {
      case Phase::Opening:
        if( boss->getHpPercent() <= 90 && !boss->getCurrentAction() )
          submerge( Phase::Submerge, 2800 );
        return;
      case Phase::Submerge:
        if( now < d.next ) return;
        relocate( boss, { d.side * 14.59f, 0.f, d.end }, -east * d.side );
        notice( d.end < 0 ? "Body Slam at the north end! Move south!" : "Body Slam at the south end! Move north!" );
        d.phase = Phase::Slam;
        d.next = now + 3600;
        return;
      case Phase::Slam:
        for( const auto& player : party )
        {
          auto safe = player->getPos();
          safe.z = -d.end * 0.6f;
          seek( safe, 2.f, player->getId() );
        }
        if( now < d.next || !cue( boss, 1860 ) ) return;
        // The sea and horizon animate relative to the stationary deck.
        // Front/back follow the end struck, independent of the head's flank.
        playDeckState( instance, 2003503, d.end < 0 ? 9 : 4 );
        d.phase = Phase::Surface;
        d.next = now + 2200;
        return;
      case Phase::Surface:
        if( now < d.next ) return;
        // The slide lands with the impact, about 2.2s after the wind-up.
        for( const auto& player : party )
        {
          auto pos = player->getPos();
          if( pos.x * d.side > 0.f && std::abs( pos.z - d.end ) < 5.f )
            hit( player, 1050 );
          if( !player->isAlive() ) continue;
          pos.z += d.end;
          displace( player, pos );
        }
        relocate( tail, { -d.side * 14.59f, 0.f, d.end }, east * d.side );
        boss->removeFlag( Entity::Untargetable | Entity::AutoAttackDisabled );
        tail->removeFlag( Entity::Untargetable | Entity::AutoAttackDisabled );
        boss->setInvincibilityType( fight.m_completedWaves >= 4 ? Common::InvincibilityNone :
                                   Common::InvincibilityStayAlive );
        if( count( 1860 ) == 1 )
        {
          status( boss, 478, 0 );
          status( tail, 477, 0 );
          cue( boss, 2165 );
          cue( tail, 2164 );
        }
        d.phase = Phase::Fighting;
        d.rotation = now;
        d.step = 0;
        d.whip = now + 23800;
        d.nextDive = now + 39500;
        if( count( 1872 ) )
        {
          completed.insert( 1872 );
          d.roar = now + 12000;
        }
        return;
      case Phase::Fighting:
        break;
      case Phase::Dive:
        for( const auto& player : party )
        {
          auto safe = player->getPos();
          safe.x = -d.lane * 1.5f;
          seek( safe, 1.5f, player->getId() );
        }
        if( now < d.next ) return;
        if( boss->hasFlag( Entity::Invisible ) )
        {
          relocate( boss, { d.lane, 0.f, -20.f }, 0.f );
          cue( boss, 1869 );
          d.next = now + 800;
          return;
        }
        if( !cue( boss, 1861 ) ) return;
        d.struck.clear();
        d.phase = Phase::Crossing;
        d.next = now;
        return;
      case Phase::Crossing:
      {
        const float fraction = std::min( 1.f, ( now - d.next ) / 1600.f );
        travel( boss, { d.lane, 0.f, -20.f + 40.f * fraction }, 0.f, now );
        for( const auto& player : party )
        {
          auto pos = player->getPos();
          if( std::abs( pos.x - d.lane ) < 8.f && std::abs( pos.z - boss->getPos().z ) <= 3.f &&
              d.struck.insert( player->getId() ).second )
          {
            hit( player, 1300 );
            pos.x = -d.lane * 1.75f;
            if( player->isAlive() ) displace( player, pos );
          }
        }
        if( fraction < 1.f ) return;
        if( d.finalDive )
        {
          submerge( Phase::Wave, 3200 );
          return;
        }
        d.side = -d.side;
        submerge( Phase::Submerge, 1100 );
        return;
      }
      case Phase::Wave:
        if( now < d.next ) return;
        if( boss->hasFlag( Entity::Invisible ) )
          relocate( boss, { 14.f, 0.f, 0.f }, -east );
        if( !cast( boss, 1872, boss, 260 ) ) return;
        playDeckState( instance, 2003503, 20 ); // tidal surge
        d.converter = false;
        if( !d.barrier )
        {
          notice( "Tidal Wave overwhelms the unprotected deck!" );
          for( const auto& player : party )
            if( player->isAlive() ) player->die();
          fight.setStatus( EncounterStatus::FAIL );
          return;
        }
        d.phase = Phase::Return;
        d.next = now + 6200;
        return;
      case Phase::Return:
        if( now < d.next || boss->getCurrentAction() ) return;
        playDeckState( instance, 2003497, barrierLower );
        if( instance && instance->getCurrentBGM() != 204 )
          instance->setCurrentBGM( 204 );
        battleTalk( 5203 );
        d.finalDive = false;
        d.end = 13.f;
        d.side = -1.f;
        submerge( Phase::Submerge, 3000 );
        return;
    }

    auto dive = [&] {
      d.lane = count( 1861 ) % 2 ? -4.f : 4.f;
      submerge( Phase::Dive, 3000 );
      notice( d.lane > 0 ? "Spinning Dive down the east lane!" : "Spinning Dive down the west lane!" );
    };
    // The pre-wave interval contains a roar, a dive or Grand Fall, a
    // northern slam and a final pass. Both orders occur in the 3.3 pulls.
    if( d.spumesAt && !count( 1872 ) )
    {
      // Every recorded pull gives the spumes roughly thirty seconds
      // before Roar, even if a burst has already crossed the HP threshold.
      if( !d.roar && now >= d.spumesAt + 30000 &&
          ( boss->getHpPercent() <= 46 || now >= d.spumesAt + 32000 ) )
      {
        if( !cue( boss, 1867 ) ) return;
        circle( 1868, boss->getPos(), 80 );
        battleTalk( 5201 );
        d.roar = now;
        d.alternate = boss->getHpPercent() <= 43;
        d.nextDive = now + 7300;
        return;
      }
      if( d.roar && count( 1860 ) == 1 && now >= d.nextDive && !boss->getCurrentAction() )
      {
        if( d.alternate )
        {
          d.fall = party.back()->getPos();
          if( !circle( 1873, d.fall, 150 ) ) return;
          d.fallAt = now + 3000;
          d.side = 1.f;
          submerge( Phase::Submerge, 2900 );
        }
        else dive();
        return;
      }
      if( d.roar && count( 1860 ) == 2 && now >= d.roar + 30000 && !boss->getCurrentAction() )
      {
        if( !d.finalDive ) battleTalk( 5202 );
        d.finalDive = true;
        if( d.alternate ) dive();
        else
        {
          d.fall = party.front()->getPos();
          if( !circle( 1873, d.fall, 150 ) ) return;
          d.fallAt = now + 3000;
          submerge( Phase::Wave, 7300 );
        }
        return;
      }
    }
    if( count( 1872 ) && now >= d.nextDive && !boss->getCurrentAction() )
    {
      d.fall = party[ count( 1873 ) % party.size() ]->getPos();
      if( !circle( 1873, d.fall, 150 ) ) return;
      d.fallAt = now + 3000;
      d.end = -d.end;
      dive();
      return;
    }
    if( count( 1872 ) && now >= d.roar && cue( boss, 1867 ) )
    {
      circle( 1868, boss->getPos(), 80 );
      d.roar = now + 35400;
      return;
    }

    // From the first split, Dread Tide -> Aqua Breath -> paired Waterspouts
    // -> Dread Tide. These are offsets from one clock, not independent
    // cooldowns that drift into each other after the boss resurfaces.
    if( now >= d.whip && cast( tail, 1856, tail, 102 ) )
      d.whip = now + 33200;
    constexpr uint32_t offsets[] = { 13800, 18000, 25100, 33600 };
    if( now < d.rotation + offsets[ d.step ] || boss->getCurrentAction() ) return;
    switch( d.step )
    {
      case 0:
      case 3:
      {
        auto target = boss->hateListGetHighest();
        if( !target || !cue( boss, 1876 ) ) return;
        circle( 1877, target->getPos(), 270 );
        break;
      }
      case 1:
        if( !cast( boss, 1855, boss, 145 ) ) return;
        break;
      case 2:
      {
        if( !cue( boss, 1858 ) ) return;
        const auto first = count( 1859 );
        for( unsigned i = 0; i < std::min< size_t >( 2, party.size() ); ++i )
          circle( 1859, party[ ( first + i ) % party.size() ]->getPos(), 100 );
        break;
      }
    }
    d.rotation = now - offsets[ d.step ];
    if( ++d.step == 4 )
    {
      d.step = 0;
      d.rotation += 33200;
    }
  }
}
