#include "LivingWorld.h"
#include "AdventurerTasks.h"
#include "OfflineMode.h"
#include "OfflineRules.h"
#include <Action/Action.h>
#include <Manager/ActionMgr.h>
#include <Inventory/Item.h>
#include "OfflineParty.h"
#include "OfflinePartyInternal.h"
#include <nlohmann/json.hpp>
#include <Actor/BNpc.h>
#include <Actor/Player.h>
#include <Exd/ExdData.h>
#include <Logging/Logger.h>
#include <Math/CalcStats.h>
#include <Manager/FateMgr.h>
#include <Manager/TerritoryMgr.h>
#include <Network/CommonActorControl.h>
#include <Network/PacketWrappers/ChatPacket.h>
#include <Network/PacketWrappers/PlayerSpawnPacket.h>
#include <Network/PacketWrappers/ModelEquipPacket.h>
#include <Network/Util/PacketUtil.h>
#include <Service.h>
#include <Territory/Territory.h>
#include <Util/UtilMath.h>
#include <WorldServer.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <fstream>
#include <random>
#include <sstream>

using namespace Sapphire;
using namespace Sapphire::World;
using namespace Sapphire::Network::Packets::WorldPackets::Server;

namespace
{
  using namespace AdventurerTasks;
  using Position = Common::Vector3;

  constexpr size_t rosterSize = 64;
  constexpr auto maxVisitors = Common::OfflineRoster::suggestions.size();
  constexpr uint32_t firstVisitorId = 0x1ffe0000;
  constexpr uint32_t journeysPerLevel = 12;
  constexpr uint64_t huntTimeoutMs = 65000;

  struct Profile {
    std::string name;
    uint8_t race = 0;
    uint8_t job = 0;
    uint8_t level = 0;
    std::string greeting;
  };

  using Profiles = std::array< Profile, rosterSize >;

  Profiles loadProfiles()
  {
    Profiles profiles;
    std::set< std::string > names;
    try
    {
      std::ifstream input( "data/xiv_offline/adventurers.json" );
      for( const auto& row : nlohmann::json::parse( input ) )
      {
        const auto slot = row.at( "slot" ).get< int >();
        const auto race = row.at( "race" ).get< int >();
        const auto job = row.at( "job" ).get< int >();
        const auto level = row.at( "level" ).get< int >();
        const auto name = row.at( "name" ).get< std::string >();
        const auto greeting = row.value( "greeting", std::string{} );
        if( slot < 1 || slot > rosterSize || !profiles[ slot - 1 ].name.empty() ||
            race < 1 || race > Common::OfflineRoster::races.size() || !OfflinePartyDetail::isCombat( job ) ||
            level < 1 || level > Common::MAX_PLAYER_LEVEL || !Common::OfflineRoster::validName( name ) ||
            greeting.size() > 255 || !names.insert( Common::OfflineRoster::key( name ) ).second )
        {
          Logger::warn( "Skipping invalid adventurer slot {}", slot );
          continue;
        }

        profiles[ slot - 1 ] = { name, static_cast< uint8_t >( race ), static_cast< uint8_t >( job ),
                                 static_cast< uint8_t >( level ), greeting };
      }
    } catch( const nlohmann::json::exception& e )
    {
      Logger::error( "Cannot load adventurers: {}", e.what() );
    }
    return profiles;
  }

  struct Traveller : OfflinePartyDetail::Companion {
    size_t profile = 0;
    Assignment assignment;
    size_t step = 0;
    std::weak_ptr< Entity::BNpc > enemy;
    Position destination{};
    uint64_t nextPlan = 0;
    uint64_t deadline = 0;
    uint64_t huntUntil = 0;
    uint32_t lastEnemyHp = 0;
    uint64_t nextFateCheck = 0;
    uint64_t departAt = 0;
    bool greeted = false;
    bool defeated = false;
  };

  struct Population {
    uint32_t territory = 0;
    bool town = false;
    VisitorRules rules;
    std::weak_ptr< Sapphire::Territory > zone;
    std::weak_ptr< Entity::Player > observer;
    std::unique_ptr< CompanionNavigation > pNavigation;
    std::array< Traveller, maxVisitors > travellers{};
    std::array< uint32_t, rosterSize > journeys{};
    std::array< std::set< uint32_t >, rosterSize > completed;
    std::deque< size_t > recent;
    Area area;
    std::vector< Position > entrances;
    std::mt19937 random;
    uint64_t nextGreeting = 0;
    bool dirty = false;
  };

  // Visitors have no session or territory cell. Only their own opponent gets
  // a reciprocal combat target, and their observer receives the visual updates.
  std::map< uint64_t, Population > populations;

  std::string progressPath( const Entity::Player& owner )
  {
    return OfflinePartyDetail::partyFolder + std::to_string( owner.getCharacterId() ) + ".journeys";
  }

  void save( const Entity::Player& owner, Population& state )
  {
    if( !state.dirty )
      return;

    std::ostringstream data;
    for( auto count : state.journeys )
      data << count << '\n';
    for( size_t i = 0; i < rosterSize; ++i )
    {
      for( auto quest : state.completed[ i ] )
        data << i << ' ' << quest << '\n';
    }
    for( auto index : state.recent )
      data << index << " 0\n";
    OfflinePartyDetail::persist( progressPath( owner ), data.str() );
    state.dirty = false;
  }

  void enter( Entity::Player& owner, Population& state, uint64_t tick )
  {
    state.territory = owner.getTerritoryId();
    auto& mgr = Common::Service< Manager::TerritoryMgr >::ref();
    const auto type = owner.getTerritoryTypeId();
    auto pZone = mgr.getTerritoryByGuId( state.territory );
    auto pInfo = mgr.getTerritoryDetail( type );
    using Use = Manager::TerritoryMgr::TerritoryIntendedUse;
    if( !pZone || !pInfo || pZone->getTerritoryTypeId() != type || mgr.isPrivateTerritory( type ) ||
        pZone->getAsQuestBattle() || pZone->getAsInstanceContent() || !pZone->getNaviProvider() )
      return;

    state.town = pInfo->data().IntendedUse == Use::Town;
    if( !state.town && pInfo->data().IntendedUse != Use::OpenWorld )
      return;

    if( !( state.town ? state.rules.townLimit : state.rules.fieldLimit ) )
      return;

    state.pNavigation = std::make_unique< CompanionNavigation >( pZone->getNaviProvider() );
    state.random.seed( static_cast< uint32_t >( owner.getCharacterId() ^ tick ^ type ) );
    state.nextGreeting = tick + 5000;
    std::ifstream progress( progressPath( owner ) );
    for( auto& count : state.journeys )
    {
      if( !( progress >> count ) )
        break;
    }
    // The original file contained only the first seven journey counters.
    size_t index;
    uint32_t quest;
    while( progress >> index >> quest )
    {
      if( index >= rosterSize )
        continue;
      if( quest )
        state.completed[ index ].insert( quest );
      else if( state.recent.size() < maxVisitors )
        state.recent.push_back( index );
    }
    state.zone = pZone;
    state.observer = owner.getAsPlayer();
    state.area = AdventurerTasks::load( type, state.rules );
    for( const auto& stop : state.area.stops )
      state.entrances.push_back( stop.position );
    if( !state.town )
    {
      for( const auto& [ id, pMob ] : pZone->getBNpcs() )
      {
        if( !pMob->getFateId() && !pMob->getTriggerOwnerId() && !pMob->getBoundEncounterId() && !pMob->getRank() )
          state.entrances.push_back( pMob->getSpawnPos() );
      }
    }
  }

  Position around( Population& state, const Position& center, float minRadius, float maxRadius )
  {
    const float angle = std::uniform_real_distribution< float >( 0.f, 6.2831853f )( state.random );
    const float radius = std::uniform_real_distribution< float >( minRadius, maxRadius )( state.random );
    return { center.x + radius * std::sin( angle ), center.y, center.z + radius * std::cos( angle ) };
  }


  size_t chooseProfile( Population& state, const Profiles& profiles, const Entity::Player& owner,
                        const std::vector< Entity::BNpcPtr >& enemies )
  {
    uint32_t localLevel = 0;
    size_t count = 0;
    for( const auto& pMob : enemies )
    {
      if( pMob && !pMob->getFateId() && !pMob->getTriggerOwnerId() && !pMob->getRank() && pMob->getEnemyType() != Common::Friendly )
      {
        localLevel += pMob->getLevel();
        ++count;
      }
    }
    if( count )
      localLevel /= count;

    std::vector< size_t > candidates;
    for( size_t i = 0; i < profiles.size(); ++i )
    {
      if( profiles[ i ].name.empty() || profiles[ i ].name == owner.getName() )
        continue;
      if( std::any_of( state.travellers.begin(), state.travellers.end(), [ i ]( const auto& t ) { return t.pActor && t.profile == i; } ) )
        continue;
      candidates.push_back( i );
    }
    if( candidates.empty() )
      return rosterSize;

    std::shuffle( candidates.begin(), candidates.end(), state.random );
    if( localLevel )
    {
      // Prefer adventurers who can actually hunt here, without scaling their saved level.
      std::stable_partition( candidates.begin(), candidates.end(), [ & ]( size_t i ) {
        const auto level = profiles[ i ].level + state.journeys[ i ] / journeysPerLevel;
        return level >= localLevel && level <= localLevel + 6;
      } );
    }
    for( auto i : candidates )
    {
      if( std::find( state.recent.begin(), state.recent.end(), i ) == state.recent.end() )
        return i;
    }
    return candidates.front();
  }

  bool place( Population& state, size_t slot, const Position& observer, bool arriving, Position& result )
  {
    std::vector< Position > starts;
    for( const auto& pos : state.entrances )
    {
      const auto d = Common::Util::distance( observer, pos );
      if( d > ( arriving ? 55.f : 15.f ) && d < ( arriving ? 82.f : 62.f ) )
        starts.push_back( pos );
    }
    std::shuffle( starts.begin(), starts.end(), state.random );
    for( size_t i = 0; i < std::min< size_t >( starts.size(), 20 ); ++i )
    {
      auto point = around( state, starts[ i ], 2.f, 5.f );
      if( std::any_of( state.travellers.begin(), state.travellers.end(), [ & ]( const auto& t ) {
            return t.pActor && Common::Util::distance( t.pActor->getPos(), point ) < 6.f;
          } ) )
        continue;
      if( state.pNavigation->place( slot, point, point, result ) )
        return true;
    }
    return false;
  }

  // Check claims only when starting an ordinary hunt.
  // Once engaged, other players can join without invalidating either side's attacks.
  bool attackable( Entity::Player& owner, const Entity::BNpcPtr& pMob )
  {
    if( !pMob || !pMob->isAlive() || pMob->isQuestEnemy() || pMob->getTerritoryId() != owner.getTerritoryId() ||
        !owner.isInRangeSet( pMob ) || pMob->getBoundInstanceId() || pMob->getPermissionInvisibility() ||
        pMob->getEnemyType() == Common::Friendly || pMob->getState() == Entity::BNpcState::Retreat ||
        pMob->getInvincibilityType() != Common::InvincibilityNone ||
        pMob->hasFlag( Entity::Untargetable | Entity::Invisible | Entity::Invincible | Entity::StayAlive | Entity::PassiveObject ) )
      return false;

    // FATE waves may have a parent monster as their trigger owner.
    return pMob->getFateId() || ( !pMob->getBoundEncounterId() && !pMob->getTriggerOwnerId() && !pMob->getRank() );
  }

  const Fate* activeFate( const Population& state, uint16_t id )
  {
    auto zone = state.zone.lock();
    auto mgr = zone ? zone->getFateMgr() : nullptr;
    return mgr && state.rules.fates ? mgr->activeFate( id ) : nullptr;
  }

  bool canFight( const Population& state, Entity::Player& owner, Entity::Player& visitor, const Entity::BNpcPtr& pMob )
  {
    if( !state.rules.combat || !visitor.isAlive() || !attackable( owner, pMob ) || visitor.getFateId() != pMob->getFateId() )
      return false;
    if( !pMob->getFateId() )
      return true;
    const auto* fate = activeFate( state, pMob->getFateId() );
    return fate && fate->inRange( visitor ) && visitor.getEffectiveLevel() <= fate->config().syncLevel;
  }

  void beginHunt( Traveller& t, const Entity::BNpcPtr& enemy, uint64_t tick )
  {
    t.enemy = enemy;
    t.lastEnemyHp = enemy->getHp();
    t.huntUntil = tick + huntTimeoutMs;
    t.nextPlan = tick;
  }

  void syncVisitor( Entity::Player& actor, uint8_t level )
  {
    if( actor.getLevelSync() == level )
      return;

    // Keep damage and mana spent between waves when the level cap changes.
    const auto hp = actor.getHp();
    const auto mp = actor.getMp();
    const auto maxHp = actor.getMaxHp();
    const auto maxMp = actor.getMaxMp();
    actor.setLevelSync( level );
    actor.calculateStats();
    auto rescale = []( uint32_t current, uint32_t before, uint32_t after ) -> uint32_t {
      return before ? ( static_cast< uint64_t >( current ) * after + before / 2 ) / before : 0;
    };
    actor.setHp( hp ? std::max( 1u, rescale( hp, maxHp, actor.getMaxHp() ) ) : 0 );
    actor.setMp( rescale( mp, maxMp, actor.getMaxMp() ) );
  }

  // Passing adventurers can take part independently of the observer's FATE
  // director. They do not have a client, a reward context or a party slot.
  void joinFate( Population& state, size_t slot, Entity::Player& owner,
                 const std::vector< Entity::BNpcPtr >& enemies, uint64_t tick )
  {
    auto& t = state.travellers[ slot ];
    auto& actor = *t.pActor;
    if( !state.rules.combat || !state.rules.fates || state.town || tick < t.nextFateCheck ||
        tick >= t.departAt || t.assignment.questId || actor.getHp() < actor.getMaxHp() / 2 ||
        ( !t.assignment.steps.empty() && t.assignment.steps.front().activity != Activity::Travel ) )
      return;

    t.nextFateCheck = tick + 3000 + state.random() % 4000;
    Entity::BNpcPtr target;
    uint8_t sync = 0;
    float best = 0.f;
    for( const auto& mob : enemies )
    {
      if( !mob || !mob->getFateId() || !attackable( owner, mob ) )
        continue;
      const auto* fate = activeFate( state, mob->getFateId() );
      if( !fate || !fate->inRange( actor ) || actor.getLevel() + 2 < fate->config().level )
        continue;

      // Spread out among nearby enemies while still allowing a shared boss.
      const auto hunters = std::count_if( state.travellers.begin(), state.travellers.end(),
                                         [ & ]( const auto& other ) { return other.enemy.lock() == mob; } );
      const float distance = Common::Util::distance( actor.getPos(), mob->getPos() );
      const float score = distance + 5.f * hunters;
      if( distance < 46.f && ( !target || score < best ) )
      {
        best = score;
        target = mob;
        sync = fate->config().syncLevel;
      }
    }
    if( !target )
      return;

    state.pNavigation->stop( slot );
    t.deadline = 0;
    t.step = 0;
    t.assignment = {};
    t.assignment.steps.push_back( { Activity::Hunt, target->getPos() } );
    actor.setFateId( target->getFateId() );
    if( actor.getLevel() > sync )
      syncVisitor( actor, sync );
    beginHunt( t, target, tick );
  }

  bool seekEnemy( Population& state, Traveller& traveller, Entity::Player& owner,
                  const std::vector< Entity::BNpcPtr >& enemies, uint32_t base, uint64_t tick, float radius = 46.f )
  {
    if( !state.rules.combat || state.town || traveller.pActor->getHp() < traveller.pActor->getMaxHp() / 2 )
      return false;

    float nearest = radius;
    Entity::BNpcPtr pTarget;
    for( const auto& pMob : enemies )
    {
      if( !attackable( owner, pMob ) || pMob->getFateId() || ( base && pMob->getBNpcBaseId() != base ) ||
          pMob->getFirstAttack().type || !static_cast< const Entity::BNpc& >( *pMob ).getHateList().empty() ||
          pMob->getLevel() > traveller.pActor->getLevel() + 1 ||
          ( !base && pMob->getLevel() + 10 < traveller.pActor->getLevel() ) ||
          Common::Util::distance( owner.getPos(), pMob->getPos() ) < 10.f ||
          std::any_of( state.travellers.begin(), state.travellers.end(), [ & ]( const auto& t ) { return t.enemy.lock() == pMob; } ) )
        continue;
      const auto distance = Common::Util::distance( traveller.pActor->getPos(), pMob->getPos() );
      if( distance < nearest )
      {
        nearest = distance;
        pTarget = pMob;
      }
    }
    if( !pTarget )
      return false;

    beginHunt( traveller, pTarget, tick );

    // Invite a nearby adventurer on difficult hunts. A visitor already
    // running an errand keeps that objective and its saved progress.
    if( state.rules.pairedHunts && pTarget->getLevel() >= traveller.pActor->getLevel() )
    {
      for( size_t slot = 0; slot < state.travellers.size(); ++slot )
      {
        auto& partner = state.travellers[ slot ];
        const auto& route = partner.assignment;
        if( !partner.pActor || partner.huntUntil || partner.departAt <= tick || route.questId ||
            ( !route.steps.empty() && route.steps.front().activity != Activity::Travel ) ||
            !partner.pActor->isAlive() ||
            partner.pActor->getLevel() + 2 < pTarget->getLevel() ||
            Common::Util::distance( partner.pActor->getPos(), traveller.pActor->getPos() ) > 30.f )
          continue;

        state.pNavigation->stop( slot );
        partner.deadline = 0;
        partner.assignment = {};
        partner.step = 0;
        partner.assignment.steps.push_back( { Activity::Hunt, pTarget->getPos() } );
        beginHunt( partner, pTarget, tick );
        partner.nextPlan = tick + 400 + state.random() % 850;
        break;
      }
    }
    return true;
  }

  bool travel( Population& state, size_t slot, const Position& goal, uint64_t tick )
  {
    auto& t = state.travellers[ slot ];
    const float distance = Common::Util::distance( t.pActor->getPos(), goal );
    const float speed = ( state.town && distance < 25.f ? 1.8f : 4.7f ) + ( state.random() % 9 ) * 0.1f;
    for( int attempt = 0; attempt < 5; ++attempt )
    {
      auto point = around( state, goal, 1.6f, 3.2f );
      if( state.pNavigation->walkTo( slot, point, speed, t.destination ) )
      {
        t.deadline = tick + 10000 + static_cast< uint64_t >( 2200.f * distance / speed );
        return true;
      }
    }
    return false;
  }

  void plan( Population& state, size_t slot, Entity::Player& owner, const std::vector< Entity::BNpcPtr >& enemies, uint64_t tick )
  {
    auto& t = state.travellers[ slot ];
    const auto& from = t.pActor->getPos();
    t.nextPlan = tick + 2200;
    if( !t.assignment.steps.empty() )
    {
      auto& goal = t.assignment.steps[ t.step ];
      if( goal.activity == Activity::Hunt && seekEnemy( state, t, owner, enemies, goal.enemy, tick ) )
        return;
      if( travel( state, slot, goal.position, tick ) )
        return;
      t.assignment = {};
    }

    t.step = 0;
    const bool departing = tick >= t.departAt;
    if( !state.area.duties.empty() && ( departing || state.random() % 4 == 0 ) )
    {
      for( const auto& duty : state.area.duties )
      {
        const auto& destination = duty.steps.front().position;
        if( t.pActor->getEffectiveLevel() < duty.level || Common::Util::distance( from, destination ) > 80.f ||
            !travel( state, slot, destination, tick ) )
          continue;

        t.assignment = duty;
        for( size_t i = 0; i < state.travellers.size(); ++i )
        {
          auto& partner = state.travellers[ i ];
          if( i == slot || !partner.pActor || !partner.pActor->isAlive() || partner.huntUntil ||
              !partner.assignment.steps.empty() || partner.pActor->getEffectiveLevel() < duty.level ||
              Common::Util::distance( from, partner.pActor->getPos() ) > 20.f )
            continue;
          if( travel( state, i, destination, tick ) )
          {
            partner.assignment = duty;
            partner.step = 0;
            break;
          }
        }
        return;
      }
    }
    if( !departing && seekEnemy( state, t, owner, enemies, 0, tick, 8.f ) )
    {
      t.assignment.steps.push_back( { Activity::Hunt, t.enemy.lock()->getPos() } );
      return;
    }
    if( !departing && state.random() % 3 != 0 )
    {
      std::vector< const Assignment* > quests;
      for( const auto& quest : state.area.quests )
      {
        if( Common::Util::distance( from, quest.steps.front().position ) > 90.f ||
            !state.area.canAccept( quest.questId, *t.pActor, state.completed[ t.profile ] ) ||
            std::any_of( state.travellers.begin(), state.travellers.end(), [ & ]( const auto& other ) {
              return other.assignment.questId == quest.questId;
            } ) )
          continue;
        quests.push_back( &quest );
      }
      std::shuffle( quests.begin(), quests.end(), state.random );
      for( size_t i = 0; i < std::min< size_t >( quests.size(), 4 ); ++i )
      {
        if( travel( state, slot, quests[ i ]->steps.front().position, tick ) )
        {
          t.assignment = *quests[ i ];
          return;
        }
      }
    }
    if( !departing && seekEnemy( state, t, owner, enemies, 0, tick ) )
    {
      t.assignment.steps.push_back( { Activity::Hunt, t.enemy.lock()->getPos() } );
      return;
    }

    std::vector< Objective > options;
    for( const auto& stop : state.area.stops )
    {
      const auto d = Common::Util::distance( from, stop.position );
      if( d > 9.f && d < 115.f && ( !departing || Common::Util::distance( owner.getPos(), stop.position ) > 85.f ) )
        options.push_back( stop );
    }
    if( options.empty() || departing )
    {
      for( const auto& point : state.entrances )
      {
        const auto d = Common::Util::distance( from, point );
        if( d > 24.f && d < 110.f && ( !departing || Common::Util::distance( owner.getPos(), point ) > 85.f ) )
          options.push_back( { Activity::Travel, point } );
      }
    }
    std::shuffle( options.begin(), options.end(), state.random );
    for( size_t i = 0; i < std::min< size_t >( options.size(), 10 ); ++i )
    {
      if( travel( state, slot, options[ i ].position, tick ) )
      {
        t.assignment.steps.push_back( options[ i ] );
        return;
      }
    }
    if( departing )
      t.departAt = tick + 20000;
  }


  void stopHunt( Entity::Player& owner, Traveller& t )
  {
    if( auto pEnemy = t.enemy.lock(); pEnemy && pEnemy->hateListHasActor( t.pActor ) )
      pEnemy->deaggro( t.pActor );
    t.pActor->setFateId( 0 );
    syncVisitor( *t.pActor, 0 );
    t.enemy.reset();
    t.huntUntil = 0;
    t.defeated = false;
    t.leaveCombat();
    t.pActor->changeTarget( Common::INVALID_GAME_OBJECT_ID64 );
    Network::Util::Packet::sendActorControl( owner, t.pActor->getId(), Network::ActorControl::SetBattle, 0 );
  }

  void retire( Entity::Player& owner, Population& state, size_t slot )
  {
    auto& t = state.travellers[ slot ];
    if( t.huntUntil )
      stopHunt( owner, t );
    t.clearEffects();
    t.pActor->clearInRangeSet();
    owner.freePlayerSpawnId( t.pActor->getId() );
    state.pNavigation->remove( slot );
    t = {};
  }

  void fight( Population& state, size_t slot, Entity::Player& owner, Entity::BNpc& enemy, uint64_t tick )
  {
    auto& t = state.travellers[ slot ];
    auto& actor = *t.pActor;
    auto& navigation = *state.pNavigation;
    const auto job = static_cast< int >( actor.getClass() );
    const auto reach = std::min( Common::OfflineRoster::attackReach( job ), 18.f );
    if( !OfflinePartyDetail::inActionRange( actor, enemy, reach, navigation ) )
    {
      t.cancelCast();
      if( tick < t.nextPlan )
        return;
      t.nextPlan = tick + 1250;
      const auto delta = actor.getPos() - enemy.getPos();
      const auto angle = std::atan2( delta.x, delta.z );
      const auto radius = enemy.getRadius() + std::min( reach - 0.4f, 5.f );
      for( float offset : { 0.f, 0.8f, -0.8f, 1.6f, -1.6f } )
      {
        const auto& pos = enemy.getPos();
        const Position point{ pos.x + radius * std::sin( angle + offset ), pos.y, pos.z + radius * std::cos( angle + offset ) };
        if( navigation.walkTo( slot, point, 5.3f, t.destination ) )
          return;
      }
      t.huntUntil = tick;
      return;
    }

    navigation.stop( slot );
    if( actor.getStance() != Common::Stance::Active )
    {
      if( tick < t.nextPlan )
        return;
      actor.setStance( Common::Stance::Active );
      actor.changeTarget( enemy.getId() );
      Network::Util::Packet::sendActorControl( owner, actor.getId(), Network::ActorControl::SetBattle, 1 );
    }

    if( actor.hasAction() )
      return;
    const auto delta = enemy.getPos() - actor.getPos();
    actor.setRot( std::atan2( delta.x, delta.z ) );

    auto& actions = Common::Service< Manager::ActionMgr >::ref();
    if( !Common::OfflineRoster::isCaster( job ) && tick >= t.nextSwing )
    {
      if( auto pWeapon = actor.getEquippedWeapon() )
      {
        actor.autoAttack( enemy.getAsChara() );
        t.nextSwing = tick + pWeapon->getDelay();
      }
    }
    if( tick < t.nextAction || actor.hasAction() || !enemy.isAlive() )
      return;
    t.nextAction = tick + 600;
    const auto action = CompanionCombat::selectAttack( actor, enemy, t.recasts, tick );
    if( !action )
      return;
    auto pData = Common::Service< Data::ExdData >::ref().getRow< Excel::Action >( action );
    if( !pData || tick < t.recasts[ pData->data().RecastGroup ] )
      return;
    actions.handleTargetedAction( actor, action, enemy.getId(), 0 );
    const auto& data = pData->data();
    const auto category = static_cast< Common::ActionCategory >( data.Category );
    t.recasts[ data.RecastGroup ] = tick + Math::CalcStats::actionTimeMs( actor, category, data.RecastTime * 100 );
  }
}// namespace

bool LivingWorld::isVisitor( uint32_t id )
{
  return id >= firstVisitorId && id < firstVisitorId + rosterSize && Common::isOfflineSession();
}

void LivingWorld::addActionTargets( Entity::Chara& source, std::set< Entity::GameObjectPtr >& targets )
{
  if( !source.isBattleNpc() && !isVisitor( source.getId() ) )
    return;
  for( const auto& [ id, state ] : populations )
  {
    if( source.getTerritoryId() != state.territory )
      continue;
    for( const auto& t : state.travellers )
    {
      auto pEnemy = t.enemy.lock();
      if( !pEnemy || !t.pActor )
        continue;
      if( t.pActor.get() == &source )
        targets.insert( pEnemy );
      else if( pEnemy.get() == &source && pEnemy->hateListHasActor( t.pActor ) )
        targets.insert( t.pActor );
    }
  }
}

bool LivingWorld::canResolveAction( Entity::Chara& source, Entity::Chara& target )
{
  for( const auto& [ id, state ] : populations )
  {
    auto pOwner = state.observer.lock();
    if( !pOwner || pOwner->getTerritoryId() != state.territory )
      continue;
    for( const auto& t : state.travellers )
    {
      if( !t.pActor || ( t.pActor.get() != &source && t.pActor.get() != &target ) )
        continue;
      auto pEnemy = t.enemy.lock();
      return canFight( state, *pOwner, *t.pActor, pEnemy ) &&
             ( &source == &target || pEnemy.get() == &target || pEnemy.get() == &source );
    }
  }
  return false;
}

void LivingWorld::credit( Entity::Player& visitor, Entity::BNpc& mob )
{
  for( auto& [ id, state ] : populations )
  {
    for( auto& t : state.travellers )
    {
      if( t.pActor && t.pActor->isAlive() && t.enemy.lock().get() == &mob &&
          ( t.pActor.get() == &visitor || mob.hateListHasActor( t.pActor ) ) )
        t.defeated = true;
    }
  }
}


void LivingWorld::update( Entity::Player& owner, uint64_t tickCount )
{
  const auto& rules = OfflineRules::get().visitors;
  if( rules.townLimit || rules.fieldLimit )
    simulate( owner, tickCount, rules );
}

void LivingWorld::logout( Entity::Player& owner )
{
  auto it = populations.find( owner.getCharacterId() );
  if( it == populations.end() )
    return;

  for( size_t i = 0; i < maxVisitors; ++i )
  {
    if( it->second.travellers[ i ].pActor )
      retire( owner, it->second, i );
  }
  save( owner, it->second );
  populations.erase( it );
}

Entity::PlayerPtr LivingWorld::visitor( const Entity::Player& owner, size_t slot )
{
  auto it = populations.find( owner.getCharacterId() );
  return it == populations.end() || slot >= maxVisitors ? nullptr : it->second.travellers[ slot ].pActor;
}

void LivingWorld::simulate( Entity::Player& owner, uint64_t tickCount, const VisitorRules& rules )
{
  const bool enabled = rules.townLimit || rules.fieldLimit;
  auto it = populations.find( owner.getCharacterId() );
  if( it != populations.end() && ( !enabled || it->second.territory != owner.getTerritoryId() ) )
    logout( owner );
  if( !enabled || !owner.isConnected() || !owner.isLoadingComplete() )
    return;

  auto& state = populations[ owner.getCharacterId() ];
  if( !state.territory )
  {
    state.rules = rules;
    enter( owner, state, tickCount );
  }
  const auto population = state.town ? rules.townLimit : rules.fieldLimit;
  if( !state.pNavigation )
    return;

  const auto& origin = owner.getPos();
  auto& navigation = *state.pNavigation;
  std::vector< CompanionNavigation::Obstacle > obstacles{ { origin, 0.4f } };
  const auto enemies = OfflineParty::nearbyEnemies( owner );
  for( const auto& pMob : enemies )
  {
    if( pMob && pMob->isAlive() && pMob->getTerritoryId() == state.territory )
      obstacles.push_back( { pMob->getPos(), pMob->getRadius() } );
  }
  navigation.update( tickCount, std::move( obstacles ) );

  static const auto profiles = loadProfiles();
  auto& server = Common::Service< WorldServer >::ref();
  for( size_t i = 0; i < maxVisitors; ++i )
  {
    auto& t = state.travellers[ i ];
    auto& pActor = t.pActor;
    Position position{};
    if( i >= population )
    {
      if( pActor )
        retire( owner, state, i );
      continue;
    }
    if( !pActor )
    {
      if( tickCount < t.nextPlan )
        continue;
      const bool arriving = t.nextPlan != 0;
      t.nextPlan = tickCount + 4000;
      const auto index = chooseProfile( state, profiles, owner, enemies );
      if( index == rosterSize || !place( state, i, origin, arriving, position ) )
        continue;

      t.profile = index;
      const auto& profile = profiles[ index ];
      const auto level = std::min< uint32_t >( Common::MAX_PLAYER_LEVEL, profile.level + state.journeys[ index ] / journeysPerLevel );
      pActor = OfflineParty::createAdventurer( owner, firstVisitorId + index, profile.name, profile.race, profile.job, level );
      pActor->setTerritoryId( state.territory );
      pActor->setTerritoryTypeId( owner.getTerritoryTypeId() );
      pActor->Chara::setPos( position, false );
      pActor->setRot( std::uniform_real_distribution< float >( -3.14f, 3.14f )( state.random ) );
      auto pSpawn = std::make_shared< PlayerSpawnPacket >( *pActor, owner );
      if( !owner.isActorSpawnIdValid( pSpawn->data().Index ) )
      {
        navigation.remove( i );
        pActor.reset();
        continue;
      }
      server.queueForPlayer( owner.getCharacterId(), pSpawn );
      state.recent.push_back( index );
      if( state.recent.size() > maxVisitors )
        state.recent.pop_front();
      state.dirty = true;
      t.nextPlan = tickCount + 300 + state.random() % 2200;
      t.departAt = tickCount + 75000 + state.random() % 105000;
      continue;
    }

    if( !navigation.sample( i, position ) || Common::Util::distance( position, origin ) > 95.f ||
        ( tickCount >= t.departAt && !t.huntUntil && Common::Util::distance( position, origin ) > 70.f ) )
    {
      retire( owner, state, i );
      t.nextPlan = tickCount + 3500 + state.random() % 8500;
      continue;
    }

    if( !pActor->isAlive() )
    {
      navigation.stop( i );
      if( t.huntUntil )
        stopHunt( owner, t );
      if( !t.deadline )
        t.deadline = tickCount + 12000;
      if( tickCount >= t.deadline )
      {
        retire( owner, state, i );
        t.nextPlan = tickCount + 12000;
      }
      continue;
    }

    if( Common::Util::distance( pActor->getPos(), position ) > 0.06f )
    {
      auto packet = OfflinePartyDetail::moveCompanion( *pActor, position, navigation.getSpeed( i ) );
      server.queueForPlayer( owner.getCharacterId(), packet );
    }

    const auto& profile = profiles[ t.profile ];
    pActor->update( tickCount );
    if( !t.huntUntil && ( t.deadline || tickCount >= t.nextPlan ) )
      joinFate( state, i, owner, enemies, tickCount );
    if( t.huntUntil )
    {
      auto pEnemy = t.enemy.lock();
      // Only time out stalled fights. Shared bosses can take longer than a minute.
      if( pEnemy && pEnemy->getHp() < t.lastEnemyHp )
      {
        t.lastEnemyHp = pEnemy->getHp();
        t.huntUntil = tickCount + huntTimeoutMs;
      }
      if( !t.defeated && tickCount < t.huntUntil && canFight( state, owner, *pActor, pEnemy ) )
      {
        fight( state, i, owner, *pEnemy, tickCount );
        continue;
      }
      const bool killed = t.defeated;
      if( killed && pActor->getFateId() )
        t.nextFateCheck = tickCount;
      stopHunt( owner, t );
      navigation.stop( i );
      t.nextPlan = tickCount + 1500 + state.random() % 2000;
      if( !killed )
      {
        t.assignment = {};
        continue;
      }
      if( --t.assignment.steps[ t.step ].count )
        continue;
      ++t.step;
    }
    else if( t.deadline )
    {
      const bool arrived = Common::Util::distance( position, t.destination ) < 1.f;
      if( !arrived && tickCount < t.deadline )
        continue;

      navigation.stop( i );
      t.deadline = 0;
      t.nextPlan = tickCount + 1200 + state.random() % 2600;
      const auto& goal = t.assignment.steps[ t.step ];
      if( !arrived || goal.activity == Activity::Hunt )
      {
        if( !arrived || !seekEnemy( state, t, owner, enemies, goal.enemy, tickCount ) )
          t.assignment = {};
        continue;
      }

      if( goal.activity == Activity::Duty )
      {
        // Visitors depart independently. Never reserve a slot or award a clear on the observer's behalf.
        retire( owner, state, i );
        t.nextPlan = tickCount + 13000 + state.random() % 20000;
        continue;
      }
      if( goal.activity != Activity::Travel )
      {
        const auto delta = goal.position - position;
        pActor->setRot( std::atan2( delta.x, delta.z ) );
        server.queueForPlayer( owner.getCharacterId(), OfflinePartyDetail::moveCompanion( *pActor, position, 0.f ) );
        t.nextPlan += goal.activity == Activity::Shop ? 10000 : 4000;
      }
      ++t.step;
    }

    if( !t.assignment.steps.empty() && t.step == t.assignment.steps.size() )
    {
      const auto quest = t.assignment.questId;
      if( quest )
        state.completed[ t.profile ].insert( quest );
      if( quest || ( rules.growth && t.assignment.steps.back().activity == Activity::Hunt ) )
      {
        auto& journeys = state.journeys[ t.profile ];
        if( rules.growth )
          ++journeys;
        state.dirty = true;
        if( rules.growth && journeys % journeysPerLevel == 0 && pActor->getLevel() < Common::MAX_PLAYER_LEVEL )
        {
          const auto previous = pActor->getLevel();
          pActor->setLevel( previous + 1 );
          OfflineParty::refreshStats( *pActor, t.gear );
          server.queueForPlayer( owner.getCharacterId(), std::make_shared< ModelEquipPacket >( *pActor ) );
          Network::Util::Packet::sendActorControl( owner, pActor->getId(), Network::ActorControl::LevelUpEffect,
                                                   profile.job, pActor->getLevel(), previous );
        }
        save( owner, state );
      }
      t.assignment = {};
    }

    if( !t.deadline && tickCount >= t.nextPlan )
      plan( state, i, owner, enemies, tickCount );

    if( !t.deadline && !t.huntUntil && rules.greetings && !profile.greeting.empty() && !t.greeted &&
        tickCount >= state.nextGreeting && !owner.isInCombat() && !owner.isInCutscene() && owner.isAlive() &&
        Common::Util::distance( position, origin ) < 9.f && navigation.hasLineOfSight( position, origin ) )
    {
      t.greeted = true;
      state.nextGreeting = tickCount + rules.greetingSeconds * 1000;
      t.nextPlan = tickCount + 3000;
      Network::Util::Packet::sendActorControlTarget( owner, pActor->getId(), Network::ActorControl::Emote, 9, 0, 1, 0, owner.getId() );
      server.queueForPlayer( owner.getCharacterId(), std::make_shared< ChatPacket >( *pActor, Common::ChatType::Say, profile.greeting ) );
    }
  }
}
