#pragma once

#include "Encounter.h"
#include "Action/Action.h"
#include "Action/ActionResultBuilder.h"
#include "Actor/BNpc.h"
#include "Actor/Player.h"
#include "Actor/EventObject.h"
#include "StatusEffect/StatusEffect.h"
#include "xiv_offline/OfflineParty.h"
#include "Territory/InstanceContent.h"

#include <algorithm>
#include <map>
#include <set>
#include <vector>
#include <cmath>

namespace Sapphire::World::Encounter::RaidPhases
{
  using Point = Common::Vector3;
  using Player = Entity::PlayerPtr;
  using Boss = Entity::BNpcPtr;

  // These IDs belong to the authored RaidCombat groups, not to the client.
  constexpr uint32_t Bismarck = 81044706;
  constexpr uint32_t BismarckHard = 72003304;
  constexpr uint32_t Cerberus = 81015125;
  constexpr uint32_t Ozma = 81055604;
  constexpr uint32_t Quickthinx = 81052203;
  constexpr uint32_t QuickthinxSavage = 81053103;

  constexpr uint32_t MoggleMogExtreme = 4620982;

  // The first fallen guard ends each of the two healing rounds. The next
  // wave reuses living guards and replaces the dead ones. Spreading damage
  // before the first kill makes the King spend more of his own health.
  inline bool restoreGuard( Encounter& fight, const EncounterWave& wave, size_t round )
  {
    if( wave.source != MoggleMogExtreme || round > 2 )
      return false;
    auto king = fight.getBNpc( wave.source );
    if( !king || !king->isAlive() )
      return false;
    uint64_t missing = 0;
    bool fallen = false;
    for( auto layout : wave.protectors )
    {
      auto guard = fight.getBNpc( layout );
      if( !guard || !guard->getMaxHp() )
        return false;
      fallen |= !guard->isAlive();
      missing += guard->getMaxHp() - guard->getHp();
    }
    if( !fallen )
      return false;
    for( auto layout : wave.protectors )
      if( auto guard = fight.getBNpc( layout ); guard->isAlive() )
      {
        guard->setHp( guard->getMaxHp() );
        guard->sendStatusEffectUpdate();
      }
    // Budget up to 40% per heal, preserving a final burn at low HP.
    const auto cost = std::min< uint64_t >( missing, king->getMaxHp() * 2 / 5 );
    king->setHp( cost >= king->getHp() ? 1u : king->getHp() - static_cast< uint32_t >( cost ) );
    king->sendStatusEffectUpdate();
    return true;
  }

  inline bool jail( const EncounterWave& wave )
  {
    return ( wave.source == Quickthinx || wave.source == QuickthinxSavage ) && wave.captiveStatus;
  }

  inline bool stomach( const EncounterWave& wave )
  {
    return wave.source == Cerberus && wave.layouts.front() == 81015140;
  }

  inline void move( const Player& player, Point to )
  {
    if( OfflineParty::isCompanion( player->getId() ) )
      OfflineParty::displace( *player, to );
    else
      player->setPos( to, false, true );
  }

  // Three Atomos share the lowest remaining health. A single-party run
  // can finish its lane without having to reach an isolated side platform.
  inline void syncAtomos( Encounter& fight, bool held )
  {
    auto middle = fight.getBNpc( 81015120 );
    auto left = fight.getBNpc( 81015121 );
    auto right = fight.getBNpc( 81015122 );
    if( !middle || !left || !right )
      return;
    // A side lane cannot finish the encounter during the add check.
    left->setInvincibilityType( middle->getInvincibilityType() );
    right->setInvincibilityType( middle->getInvincibilityType() );
    const auto hp = std::max( held ? 1u : 0u, std::min( { middle->getHp(), left->getHp(), right->getHp() } ) );
    for( const auto& enemy : { middle, left, right } )
    {
      if( !enemy->isAlive() || enemy->getHp() <= hp )
        continue;
      if( hp )
        enemy->setHp( hp );
      else
        enemy->takeDamage( enemy->getHp(), false );
    }
  }

  // A living True Heart buffs the boss on contact. Its travel timer is
  // separate from the lethal countdown on the four jails.
  inline void advanceHeart( Encounter& fight, const EncounterWave& wave, uint64_t now, uint64_t& deadline )
  {
    if( !deadline || ( wave.source != Quickthinx && wave.source != QuickthinxSavage ) || jail( wave ) )
      return;
    auto heart = fight.getBNpc( wave.layouts.front() );
    if( !heart || !heart->isAlive() )
    {
      deadline = 0;
      return;
    }
    const auto boss = fight.getBNpc( wave.source );
    if( !boss || !boss->isAlive() )
      return;
    const auto elapsed = now - std::min( now, deadline - wave.deadlineMs );
    const auto progress = std::min( 1.f, elapsed / 15000.f );
    const Point origin{ 0, 0, 20 };
    const auto target = boss->getPos();
    Point pos{ origin.x + progress * ( target.x - origin.x ), target.y,
               origin.z + progress * ( target.z - origin.z ) };
    heart->setPos( pos, false );
    heart->sendPositionUpdate( now );
    if( std::hypot( pos.x - target.x, pos.z - target.z ) > 1.f )
      return;
    deadline = 0;
    boss->heal( boss->getMaxHp() * 15 / 1000 );
    const auto stacks = wave.source == QuickthinxSavage ? 4 : 1;
    auto buff = StatusEffect::make_StatusEffect( 1012, boss, boss, 30000, 3000 );
    buff->setParam( stacks );
    buff->setModifier( Common::ParamModifier::DamageDealtPercent, stacks * 10 );
    boss->addStatusEffect( buff );
    heart->takeDamage( heart->getHp(), false );
  }

  using Parties = std::map< uint64_t, std::vector< Player > >;

  inline uint64_t group( const Player& player )
  {
    return player->getPartyId() ? player->getPartyId() : player->getId();
  }

  inline Point platform( bool ozma, size_t index )
  {
    static const Point atomos[] = { { -27, 95.25f, 44 }, { 0, 95.25f, 4 }, { 27, 95.25f, 44 } };
    static const Point outer[] = { { 263, -444.9f, -420 }, { 280, -444.9f, -390 }, { 297, -444.9f, -420 } };
    return ( ozma ? outer : atomos )[ index % 3 ];
  }

  inline void assignPlatforms( InstanceContent& area, bool ozma )
  {
    Parties parties;
    std::set< Entity::GameObjectPtr > members;
    for( const auto& [ id, player ] : area.getPlayers() )
      if( area.isPlayerBound( id ) )
      {
        members.insert( player );
        OfflineParty::addActionTargets( *player, members, false, false );
      }
    for( const auto& actor : members )
      if( auto player = actor->getAsPlayer(); player && player->isAlive() && player->getTerritoryId() == area.getGuId() &&
          ( area.isPlayerBound( player->getId() ) || OfflineParty::isCompanion( player->getId() ) ) )
        parties[ group( player ) ].push_back( player );
    size_t index = parties.size() == 1 ? 1 : 0;
    for( const auto& [ party, players ] : parties )
    {
      const auto to = platform( ozma, index++ );
      for( const auto& player : players )
        move( player, to );
    }
  }

  inline std::vector< Player > participants( const Encounter& fight, const Boss& boss, const InstanceContentPtr& area, bool includeDead )
  {
    // Include healers without enmity and fallen party members on the return trip.
    std::set< Entity::GameObjectPtr > candidates;
    for( auto actor : boss->getHateList() )
      if( actor && actor->isPlayer() )
        candidates.insert( actor );
    if( area )
      for( const auto& [ id, player ] : area->getPlayers() )
        if( area->isPlayerBound( id ) )
        {
          candidates.insert( player );
          OfflineParty::addActionTargets( *player, candidates, false, includeDead );
        }
    std::vector< Player > players;
    for( const auto& actor : candidates )
    {
      auto player = actor->getAsPlayer();
      if( !player || ( !player->isAlive() && !includeDead ) || player->getTerritoryId() != boss->getTerritoryId() )
        continue;
      if( fight.isPositionInside( player->getPos() ) )
        players.push_back( player );
    }
    std::sort( players.begin(), players.end(), []( const auto& a, const auto& b ){ return a->getId() < b->getId(); } );
    return players;
  }

  inline bool echoes( const EncounterWave& wave )
  {
    return wave.source == Ozma && wave.layouts.front() == 81055614;
  }

  inline Point echoPad( size_t index )
  {
    static const Point pads[] = { { 257.48f, -513.35f, -423 }, { 280, -513.35f, -384 }, { 302.52f, -513.35f, -423 } };
    return pads[ index % 3 ];
  }

  // Each circle opens the next party's Echo. A short party shares the
  // lower floor and can clear all three lanes in succession.
  inline void updateEchoes( Encounter& fight, const InstanceContentPtr& area )
  {
    auto boss = fight.getBNpc( Ozma );
    if( !boss )
      return;
    std::set< uint64_t > groups;
    bool occupied[ 3 ]{};
    for( const auto& player : participants( fight, boss, area, true ) )
    {
      groups.insert( group( player ) );
      if( !player->isAlive() )
        continue;
      for( size_t i = 0; i < 3; ++i )
      {
        const auto delta = player->getPos() - echoPad( i );
        if( std::abs( delta.y ) < 4.f && std::hypot( delta.x, delta.z ) <= 4.f )
          occupied[ i ] = true;
      }
    }
    for( size_t i = 0; i < 3; ++i )
      if( auto echo = fight.getBNpc( 81055614 + i ); echo && echo->isAlive() )
      {
        const auto shield = groups.size() >= 3 && !occupied[ ( i + 2 ) % 3 ];
        const auto mode = shield ? Common::InvincibilityIgnoreDamage : Common::InvincibilityNone;
        if( echo->getInvincibilityType() != mode )
          echo->setInvincibilityType( mode );
      }
  }

  inline void signal( const Boss& boss, const TerritoryPtr& area, uint32_t action )
  {
    Action::ActionResultBuilder cue( boss, action, 0.f, area->getNextActionResultId(), 0 );
    cue.setMainTarget( boss->getId() );
    cue.sendActionResults( { boss } );
  }

  inline void relocate( const Encounter& fight, const EncounterWave& wave, const Boss& boss, const InstanceContentPtr& area, bool enter )
  {
    if( !boss || ( wave.source != Bismarck && wave.source != Ozma && !stomach( wave ) ) )
      return;
    auto players = participants( fight, boss, area, !enter );
    std::set< uint64_t > parties;
    for( const auto& player : players )
      parties.insert( group( player ) );
    for( size_t i = 0; i < players.size(); ++i )
    {
      const auto& player = players[ i ];
      if( wave.source == Bismarck )
        move( player, enter ? Point{ -6, 0, 0 } : Point{ 10, 0, 0 } );
      else if( wave.source == Ozma )
      {
        if( enter )
        {
          if( auto cast = player->getCurrentAction() )
            cast->interrupt();
          if( echoes( wave ) )
            move( player, echoPad( parties.size() == 1 ? 1 :
                  std::distance( parties.begin(), parties.find( group( player ) ) ) ) );
          else
            move( player, { 280, -518.5f, -403 } );
        }
        else
          move( player, platform( true, parties.size() == 1 ? 1 :
                 std::distance( parties.begin(), parties.find( group( player ) ) ) ) );
      }
      else if( enter )
      {
        // A full alliance sends the middle party inside. In smaller groups
        // take a third of the roster and leave the main tank outside.
        if( parties.size() == 3 && players.size() >= 3 )
        {
          if( group( player ) != *std::next( parties.begin() ) )
            continue;
        }
        else if( players.size() > 1 )
        {
          const auto tank = boss->hateListGetHighest();
          if( player == tank )
            continue;
          const auto before = std::count_if( players.begin(), players.begin() + i, [&]( const auto& p ){ return p != tank; } );
          if( before % 3 != 0 )
            continue;
        }
        move( player, { 0, -500.12f, -198 } );
      }
      else if( player->getPos().y < -490.f )
        move( player, { 0, 129.3f, -193 } );
    }
  }

  inline void devices( const InstanceContentPtr& instance, const EncounterWave& wave, size_t index )
  {
    if( !instance || ( wave.source != Bismarck && wave.source != BismarckHard && !stomach( wave ) ) )
      return;
    for( size_t i = 0; i < wave.switches.size(); ++i )
      if( auto item = instance->getEObjByName( wave.switches[ i ] ) )
        if( ( item->getPermissionInvisibility() != 0 ) != ( i != index ) )
          item->setHidden( i != index );
  }
}
