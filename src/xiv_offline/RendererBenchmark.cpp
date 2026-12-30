#include "RendererBenchmark.h"

#include "CompanionCombat.h"
#include "CompanionNavigation.h"
#include "OfflineMode.h"
#include "OfflineParty.h"
#include "OfflinePartyInternal.h"
#include "OfflineRoster.h"

#include <Actor/BNpc.h>
#include <Actor/Player.h>
#include <Encounter/Encounter.h>
#include <Exd/ExdData.h>
#include <Inventory/Item.h>
#include <Logging/Logger.h>
#include <Manager/ActionMgr.h>
#include <Manager/TerritoryMgr.h>
#include <Manager/WarpMgr.h>
#include <Math/CalcStats.h>
#include <Network/CommonActorControl.h>
#include <Network/PacketWrappers/PlayerSpawnPacket.h>
#include <Network/Util/PacketUtil.h>
#include <Service.h>
#include <Territory/Territory.h>
#include <Util/Util.h>
#include <Util/UtilMath.h>
#include <WorldServer.h>
#include <nlohmann/json.hpp>

#include <algorithm>
#include <charconv>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <memory>

using namespace Sapphire;
using namespace Sapphire::World;
using namespace Sapphire::Network::Packets::WorldPackets::Server;

namespace fs = std::filesystem;

namespace
{
  using Scenario = RendererBenchmark::Scenario;
  using Position = Common::Vector3;
  using Clock = std::chrono::steady_clock;

  constexpr size_t perNav = Common::OfflineRoster::suggestions.size();
  constexpr uint64_t settleMs = 2000;
  constexpr uint64_t holdMs = 1500;
  constexpr uint64_t prepareTimeoutMs = 120000;
  constexpr uint64_t warpAfterMs = 4000;
  constexpr uint64_t staggerMs = 200;
  constexpr uint64_t reviveAfterMs = 4000;
  constexpr uint32_t shroudType = 148;
  constexpr uint32_t gridaniaType = 132;
  constexpr float stillRadius = 3.f;
  constexpr float traversalDistance = 20.f;
  constexpr uint8_t fighterLevel = 35;
  constexpr uint8_t moverLevel = 20;
  constexpr uint32_t enemyHp = 500000;
  constexpr uint32_t firstEnemyLayout = 0x80b00000u;
  constexpr unsigned placementBudget = 40;
  constexpr unsigned placementLimit = 6000;
  constexpr float pi = 3.14159265f;

  enum class Phase
  {
    Preparing,
    Ready,
    Running,
    Complete,
    Failed
  };
  enum class Role
  {
    Mover,
    Tank,
    Healer,
    Caster,
    Melee,
    Ranged
  };

  const char* phaseName( Phase phase )
  {
    switch( phase )
    {
      case Phase::Preparing:
        return "preparing";
      case Phase::Ready:
        return "ready";
      case Phase::Running:
        return "running";
      case Phase::Complete:
        return "complete";
      default:
        return "failed";
    }
  }

  // A pool of navigation crowds. One crowd holds only a party's worth of agents.
  struct Crowd {
    std::vector< std::unique_ptr< CompanionNavigation > > navs;

    Crowd( const std::shared_ptr< Common::Navi::NaviProvider >& pProvider, size_t slots )
    {
      for( size_t i = 0; i < slots; i += perNav )
        navs.push_back( std::make_unique< CompanionNavigation >( pProvider ) );
    }

    CompanionNavigation& at( size_t slot ) { return *navs[ slot / perNav ]; }
    static size_t local( size_t slot ) { return slot % perNav; }
  };

  struct Member {
    OfflinePartyDetail::Companion c;
    size_t slot{ 0 };
    Role role{ Role::Mover };
    size_t group{ 0 };
    size_t index{ 0 };
    std::string name;
    uint8_t job{ 0 };
    uint8_t race{ 1 };
    uint8_t level{ 1 };
    float speed{ 2.f };
    uint64_t engageAt{ 0 };
    uint32_t approaches{ 0 };
    uint32_t accepted{ 0 };
    uint32_t rejected{ 0 };
    uint64_t deadSince{ 0 };
    uint64_t deadline{ 0 };
    uint64_t checkAt{ 0 };
    uint64_t nextHeal{ 0 };
    size_t waypoint{ 0 };
    Position destination{};
    Position checkPoint{};
    float travelled{ 0.f };
    uint32_t hits{ 0 };
    uint32_t heals{ 0 };
  };

  struct Enemy {
    Entity::BNpcPtr pEnemy;
    size_t group{ 0 };
    uint64_t nextAggro{ 0 };
  };

  struct State {
    RendererBenchmark::Config config;
    RendererBenchmark::Plan plan;
    std::string scenarioText;
    Phase phase{ Phase::Preparing };
    bool begun{ false };
    std::string error;
    uint32_t territoryType{ 0 };
    uint32_t territoryGuid{ 0 };
    uint64_t beganTick{ 0 };
    uint64_t settleAt{ 0 };
    uint64_t readyAt{ 0 };
    Clock::time_point runStart{};
    uint64_t frozenElapsed{ 0 };
    Clock::time_point lastWrite{};
    Position start{};
    Position position{};
    double displacement{ 0.0 };
    double maxDisplacement{ 0.0 };
    uint32_t peakActors{ 0 };
    uint64_t moves{ 0 };
    uint64_t actions{ 0 };
    uint64_t impacts{ 0 };
    uint64_t heals{ 0 };

    std::vector< Member > members;
    std::vector< Enemy > enemies;
    std::unique_ptr< Crowd > crowd;
    std::weak_ptr< Sapphire::Territory > zone;
    bool initialized{ false };
    size_t placed{ 0 };
    unsigned attempts{ 0 };
    Position origin{};
    float forward{ 0.f };
    bool warpRequested{ false };
    bool arrived{ false };
    bool noSpawnSlot{ false };
  };

  State& state()
  {
    static State instance;
    return instance;
  }

  bool terminal( const State& s )
  {
    return s.phase == Phase::Complete || s.phase == Phase::Failed;
  }

  uint64_t elapsedMs( const State& s )
  {
    if( s.phase == Phase::Running )
      return static_cast< uint64_t >( std::chrono::duration_cast< std::chrono::milliseconds >( Clock::now() - s.runStart ).count() );
    return terminal( s ) ? s.frozenElapsed : 0;
  }

  Member* member( State& s, uint32_t id )
  {
    if( !RendererBenchmark::isActor( id ) )
      return nullptr;
    const size_t index = id - RendererBenchmark::firstActorId;
    if( index >= s.members.size() || !s.members[ index ].c.pActor || s.members[ index ].c.pActor->getId() != id )
      return nullptr;
    return &s.members[ index ];
  }

  Enemy* enemyOf( State& s, size_t group )
  {
    for( auto& enemy : s.enemies )
      if( enemy.group == group )
        return &enemy;
    return nullptr;
  }

  bool active( const State& s )
  {
    return s.phase == Phase::Running && !s.members.empty();
  }

  void toArray( float ( &out )[ 3 ], const Position& p )
  {
    out[ 0 ] = p.x;
    out[ 1 ] = p.y;
    out[ 2 ] = p.z;
  }

  void writeStatus( State& s, bool force )
  {
    if( s.config.directory.empty() )
      return;
    const auto now = Clock::now();
    if( !force && now - s.lastWrite < std::chrono::milliseconds( 250 ) )
      return;
    s.lastWrite = now;

    RendererBenchmark::Status status;
    status.scenario = s.scenarioText;
    status.phase = phaseName( s.phase );
    status.elapsedMs = elapsedMs( s );
    status.actors = s.peakActors;
    status.moves = s.moves;
    status.actions = s.actions;
    status.impacts = s.impacts;
    status.attackers = static_cast< uint32_t >( std::count_if( s.members.begin(), s.members.end(), []( const Member& m ) {
      return m.role != Role::Mover && m.hits > 0;
    } ) );
    status.heals = s.heals;
    status.territory = s.territoryType;
    toArray( status.start, s.start );
    toArray( status.position, s.position );
    status.displacement = s.displacement;
    if( s.phase == Phase::Failed )
      status.error = s.error.empty() ? "benchmark failed" : s.error;

    // A final result is immutable. It must not replace the progress file
    // while the launcher is sampling it: Windows can deny that rename, and
    // a completed encounter has no later update to publish another result.
    const auto target = s.config.directory / ( terminal( s ) ? "benchmark.json" : "progress.json" );
    const auto temp = s.config.directory / "benchmark.json.tmp";
    {
      std::ofstream out( temp, std::ios::binary | std::ios::trunc );
      for( const auto& m : s.members )
        if( m.role != Role::Mover )
          status.fighters.push_back( { m.name, m.hits, m.heals, m.accepted, m.rejected, m.approaches, m.travelled } );
      out << RendererBenchmark::statusJson( status ) << '\n';
      out.close();
      if( !out )
      {
        Logger::warn( "Cannot write benchmark status {}", temp.string() );
        return;
      }
    }
    std::error_code ec;
    fs::rename( temp, target, ec );
    if( ec )
    {
      Logger::warn( "Cannot publish benchmark status {}: {}", target.string(), ec.message() );
      fs::remove( temp, ec );
    }
  }

  // Remove every scripted actor and enemy. Safe after a territory change: the viewer's spawn table is
  // already empty and the old zone, if it still exists, owns the enemy actors.
  void retire( State& s, Entity::Player* pOwner )
  {
    for( auto& m : s.members )
    {
      auto pActor = m.c.pActor;
      if( !pActor )
        continue;
      m.c.cancelCast();
      m.c.leaveCombat();
      m.c.clearEffects();
      pActor->clearInRangeSet();
      if( pOwner )
        pOwner->freePlayerSpawnId( pActor->getId() );
      m.c.pActor.reset();
    }
    auto pZone = s.zone.lock();
    for( auto& e : s.enemies )
    {
      if( e.pEnemy && pZone )
      {
        e.pEnemy->hateListClear();
        pZone->removeActor( e.pEnemy );
      }
      e.pEnemy.reset();
    }
    s.enemies.clear();
    s.crowd.reset();
  }

  RendererBenchmark::Metrics measure( const State& s )
  {
    RendererBenchmark::Metrics metrics;
    metrics.actors = s.peakActors;
    metrics.impacts = static_cast< uint32_t >( s.impacts );
    metrics.heals = static_cast< uint32_t >( s.heals );
    metrics.maxDisplacement = s.maxDisplacement;
    metrics.arrived = s.arrived;
    for( const auto& m : s.members )
    {
      if( m.role == Role::Mover )
      {
        if( m.travelled < s.plan.moverTravel )
          metrics.stalled.push_back( m.name );
        continue;
      }
      if( m.hits )
        ++metrics.attackers;
      else
        metrics.silent.push_back( m.name );
      if( m.role == Role::Healer && !m.heals )
        metrics.unhealed.push_back( m.name );
    }
    return metrics;
  }

  void fail( State& s, Entity::Player* pOwner, const std::string& message )
  {
    if( terminal( s ) )
      return;
    if( s.phase == Phase::Running )
      s.frozenElapsed = elapsedMs( s );
    Logger::error( "Renderer benchmark failed: {}", message );
    s.error = message.empty() ? "benchmark failed" : message;
    s.phase = Phase::Failed;
    retire( s, pOwner );
    writeStatus( s, true );
  }

  void finish( State& s, Entity::Player& owner )
  {
    s.frozenElapsed = std::max< uint64_t >( elapsedMs( s ), RendererBenchmark::windowMs );
    const auto missing = RendererBenchmark::shortfall( s.config.scenario, measure( s ) );
    if( !missing.empty() )
    {
      fail( s, &owner, missing );
      return;
    }
    s.phase = Phase::Complete;
    retire( s, &owner );
    writeStatus( s, true );
    Logger::info( "Renderer benchmark {} complete", s.scenarioText );
  }

  uint32_t expectedTerritory( Scenario scenario )
  {
    return scenario == Scenario::Baseline || scenario == Scenario::CrowdedCity ? gridaniaType : shroudType;
  }

  float fraction( float value )
  {
    return value - std::floor( value );
  }

  // Low-discrepancy points on an arc and ring, so retries cover the area without any randomness.
  Position candidate( const Position& center, float heading, float spread, float minRadius, float maxRadius, size_t k )
  {
    const float a = fraction( static_cast< float >( k ) * 0.61803399f );
    const float b = fraction( static_cast< float >( k ) * 0.75487767f );
    const float angle = heading + spread * ( 2.f * a - 1.f );
    const float radius = minRadius + ( maxRadius - minRadius ) * b;
    return { center.x + radius * std::sin( angle ), center.y, center.z + radius * std::cos( angle ) };
  }

  float flat( const Position& a, const Position& b )
  {
    return std::hypot( a.x - b.x, a.z - b.z );
  }

  Position ahead( const State& s, float forward, float side )
  {
    const float fx = std::sin( s.forward ), fz = std::cos( s.forward );
    return { s.origin.x + fx * forward + fz * side, s.origin.y, s.origin.z + fz * forward - fx * side };
  }

  // Keep the outside parties on the road, not behind the Shroud gate posts.
  // Still require a path from the observer and a firing line to each target.
  Position formation( const State& s, size_t group, bool enemy )
  {
    if( s.plan.groups == 1 )
      return ahead( s, enemy ? 20.f : 11.f, 0.f );
    const float lane = static_cast< float >( group ) - ( static_cast< float >( s.plan.groups ) - 1.f ) * 0.5f;
    return ahead( s, enemy ? 13.f : 7.f, lane * ( enemy ? 5.f : 4.f ) );
  }

  bool nearEnemyOrGroup( const State& s, const Position& p, float radius )
  {
    for( size_t g = 0; g < s.plan.groups; ++g )
      if( flat( p, formation( s, g, true ) ) < radius || flat( p, formation( s, g, false ) ) < radius )
        return true;
    return false;
  }

  // Keep a movement route away from the fight so scripted movers never walk through combatants.
  bool inFight( const State& s, const Position& p )
  {
    return nearEnemyOrGroup( s, p, 7.f );
  }

  bool snap( Sapphire::Territory& zone, const Position& raw, Position& result )
  {
    auto pNavi = zone.getNaviProvider();
    if( !pNavi )
      return false;
    result = pNavi->findNearestPosition( raw.x, raw.y, raw.z );
    return flat( result, raw ) < 1.5f && std::abs( result.y - raw.y ) < 2.5f;
  }

  struct Layout {
    Role role;
    Common::ClassJob job;
    const char* title;
  };

  std::vector< Layout > roster( Scenario scenario )
  {
    using Common::ClassJob;
    const std::vector< Layout > party{ { Role::Tank, ClassJob::Paladin, "Vanguard" },
                                       { Role::Healer, ClassJob::Whitemage, "Medic" },
                                       { Role::Caster, ClassJob::Blackmage, "Sorcerer" },
                                       { Role::Melee, ClassJob::Dragoon, "Striker" } };
    if( scenario == Scenario::Skirmish )
      return { { Role::Tank, ClassJob::Paladin, "Vanguard" },
               { Role::Melee, ClassJob::Dragoon, "Striker" },
               { Role::Ranged, ClassJob::Bard, "Ranger" },
               { Role::Caster, ClassJob::Blackmage, "Sorcerer" } };
    return party;
  }

  void define( State& s )
  {
    using Common::ClassJob;
    static constexpr ClassJob moverJobs[]{ ClassJob::Conjurer, ClassJob::Archer, ClassJob::Lancer, ClassJob::Pugilist,
                                           ClassJob::Marauder, ClassJob::Thaumaturge, ClassJob::Gladiator };
    const bool town = s.config.scenario == Scenario::CrowdedCity;
    for( uint32_t i = 0; i < s.plan.movers; ++i )
    {
      Member m;
      m.role = Role::Mover;
      m.name = "Walker " + std::to_string( i + 1 );
      m.job = static_cast< uint8_t >( moverJobs[ i % std::size( moverJobs ) ] );
      m.race = static_cast< uint8_t >( 1 + i % 6 );
      m.level = moverLevel;
      m.index = i;
      m.speed = town ? 1.9f + static_cast< float >( i % 3 ) * 0.4f : ( i % 2 ? 2.4f : 5.2f );
      s.members.push_back( std::move( m ) );
    }
    const auto layout = roster( s.config.scenario );
    for( uint32_t i = 0; i < s.plan.fighters; ++i )
    {
      const auto& entry = layout[ i % layout.size() ];
      Member m;
      m.role = entry.role;
      m.group = i / layout.size();
      m.index = i % layout.size();
      m.name = std::string( entry.title ) + " " + std::to_string( m.group + 1 );
      m.job = static_cast< uint8_t >( entry.job );
      m.race = static_cast< uint8_t >( 1 + ( s.plan.movers + i ) % 6 );
      m.level = fighterLevel;
      s.members.push_back( std::move( m ) );
    }
    for( size_t i = 0; i < s.members.size(); ++i )
      s.members[ i ].slot = i;
  }

  Entity::BNpcPtr chooseTemplate( Sapphire::Territory& zone, const Position& origin )
  {
    Entity::BNpcPtr best;
    float bestDistance = 0.f;
    for( const auto& [ id, pMob ] : zone.getBNpcs() )
    {
      if( !pMob || !pMob->isAlive() || pMob->getFateId() || pMob->getTriggerOwnerId() || pMob->getBoundEncounterId() ||
          pMob->getBoundInstanceId() || pMob->getRank() || pMob->isQuestEnemy() || !pMob->getLevel() ||
          pMob->getEnemyType() == Common::Friendly || ( pMob->getLayoutId() & 0x80000000u ) ||
          pMob->hasFlag( Entity::Untargetable | Entity::Invisible | Entity::Invincible | Entity::StayAlive |
                         Entity::PassiveObject | Entity::EncounterAdd ) )
        continue;
      const auto distance = Common::Util::distance( pMob->getSpawnPos(), origin );
      if( !best || distance < bestDistance || ( distance == bestDistance && pMob->getLayoutId() < best->getLayoutId() ) )
      {
        best = pMob;
        bestDistance = distance;
      }
    }
    return best;
  }

  // Returns an error message, or an empty string when the enemies exist.
  std::string createEnemies( State& s, Sapphire::Territory& zone )
  {
    if( !s.plan.enemies )
      return {};
    auto pTemplate = chooseTemplate( zone, s.origin );
    if( !pTemplate )
      return "no ordinary enemy spawn exists in this zone to clone";
    Encounter::EncounterBNpc proto{};
    proto.layoutId = pTemplate->getLayoutId();
    proto.hp = enemyHp;
    proto.type = Common::BNpcType::Enemy;
    for( size_t g = 0; g < s.plan.enemies; ++g )
    {
      const auto center = formation( s, g, true );
      Entity::BNpcPtr pEnemy;
      for( size_t k = 0; k < 200 && !pEnemy; ++k )
      {
        Position raw = center, snapped{};
        if( k )
          raw = candidate( center, 0.f, pi, 0.5f, 6.f, k );
        if( !snap( zone, raw, snapped ) || !s.crowd->at( 0 ).hasClearPath( s.origin, snapped ) ||
            !s.crowd->at( 0 ).hasLineOfSight( s.origin, snapped ) )
          continue;
        uint32_t layout = firstEnemyLayout + static_cast< uint32_t >( g );
        while( zone.getActiveBNpcByLayoutId( layout ) )
          layout += 0x100;
        pEnemy = zone.createEncounterBNpc( proto, layout, fighterLevel, snapped );
      }
      if( !pEnemy )
        return "cannot place an enemy on the navigation mesh";
      // BNpc::init recalculates template HP. Match Encounter's post-init
      // override before the first spawn packet, including for a level-one template.
      pEnemy->setEncounterHp( proto.hp );
      pEnemy->setFlag( Entity::NoRoam );
      pEnemy->setRot( std::atan2( s.origin.x - pEnemy->getPos().x, s.origin.z - pEnemy->getPos().z ) );
      zone.pushActor( pEnemy );
      s.enemies.push_back( { pEnemy, g, 0 } );
    }
    return {};
  }

  Position patrolPoint( const State& s, const Member& m, size_t step )
  {
    const bool town = s.config.scenario == Scenario::CrowdedCity;
    const size_t k = m.index * 37 + step * 11 + 3;
    return candidate( s.origin, s.forward, town ? pi : 1.45f, town ? 4.f : 6.f, town ? 24.f : 18.f, k );
  }

  bool placeMember( State& s, Entity::Player& owner, Sapphire::Territory& zone, Member& m )
  {
    auto& nav = s.crowd->at( m.slot );
    const bool mover = m.role == Role::Mover;
    const bool town = s.config.scenario == Scenario::CrowdedCity;
    const float separation = town ? 1.6f : mover ? 2.5f
                                                 : 1.3f;
    for( unsigned budget = 0; budget < placementBudget; ++budget )
    {
      const size_t k = s.attempts++;
      Position raw;
      if( mover )
      {
        // Prefer the observer's view. Dense towns fall back to the whole ring.
        raw = candidate( s.origin, s.forward, k < 200 && !town ? 1.4f : pi, town ? 3.f : 5.f, town ? 22.f : 16.f, k );
        if( inFight( s, raw ) )
          continue;
      }
      else
        raw = candidate( formation( s, m.group, false ), s.forward, pi, 1.2f, 4.f, k );

      Position snapped{};
      if( !snap( zone, raw, snapped ) )
        continue;
      bool crowded = false;
      for( const auto& other : s.members )
        crowded = crowded || ( other.c.pActor && flat( other.c.pActor->getPos(), snapped ) < separation );
      for( const auto& e : s.enemies )
        crowded = crowded || ( e.pEnemy && flat( e.pEnemy->getPos(), snapped ) < 3.f );
      if( crowded )
        continue;

      Position landing{};
      if( !nav.place( Crowd::local( m.slot ), owner.getPos(), snapped, landing ) )
        continue;

      // A reachable patrol point can be on the wrong side of a gate post.
      // Establish an unobstructed initial firing line for every group.
      if( !mover )
      {
        const auto& target = s.enemies.at( m.group ).pEnemy;
        if( !nav.hasLineOfSight( landing, target->getPos(), target->getId() ) )
        {
          nav.remove( Crowd::local( m.slot ) );
          continue;
        }
      }
      const auto id = RendererBenchmark::firstActorId + static_cast< uint32_t >( m.slot );
      auto pActor = RendererBenchmark::createActor( owner, id, m.name, m.race, m.job, m.level );
      pActor->setTerritoryId( owner.getTerritoryId() );
      pActor->setTerritoryTypeId( owner.getTerritoryTypeId() );
      pActor->Chara::setPos( landing, false );
      // Face the fight, or the observer when there is none.
      const float facing = s.plan.enemies ? s.forward : s.forward + pi;
      pActor->setRot( facing );
      auto pSpawn = std::make_shared< PlayerSpawnPacket >( *pActor, owner );
      if( !owner.isActorSpawnIdValid( pSpawn->data().Index ) )
      {
        nav.remove( Crowd::local( m.slot ) );
        s.noSpawnSlot = true;
        s.attempts = placementLimit + 1;
        return false;
      }
      Common::Service< WorldServer >::ref().queueForPlayer( owner.getCharacterId(), pSpawn );
      nav.setActorId( Crowd::local( m.slot ), id );
      m.c.pActor = pActor;
      m.checkPoint = landing;
      return true;
    }
    return false;
  }

  uint32_t visibleActors( State& s, Entity::Player& owner )
  {
    uint32_t count = 0;
    for( const auto& m : s.members )
      if( m.c.pActor && owner.hasSpawnedActor( m.c.pActor->getId() ) )
        ++count;
    return count;
  }

  // Builds the fixture over several updates. Returns true once every actor is placed and visible.
  bool build( State& s, Entity::Player& owner, uint64_t tick )
  {
    if( !s.initialized )
    {
      s.initialized = true;
      auto pZone = Common::Service< Manager::TerritoryMgr >::ref().getTerritoryByGuId( owner.getTerritoryId() );
      if( !pZone )
      {
        fail( s, &owner, "observer territory is not loaded" );
        return false;
      }
      s.zone = pZone;
      s.territoryGuid = owner.getTerritoryId();
      s.origin = owner.getPos();
      s.forward = owner.getRot();
      s.start = s.origin;
      define( s );
      if( !s.members.empty() )
      {
        auto pNavi = pZone->getNaviProvider();
        if( !pNavi || !pNavi->hasNaviMesh() )
        {
          fail( s, &owner, "zone has no navigation mesh" );
          return false;
        }
        s.crowd = std::make_unique< Crowd >( pNavi, s.members.size() );
      }
      if( const auto error = createEnemies( s, *pZone ); !error.empty() )
      {
        fail( s, &owner, error );
        return false;
      }
    }

    auto pZone = s.zone.lock();
    if( !pZone )
    {
      fail( s, &owner, "benchmark territory disappeared" );
      return false;
    }
    while( s.placed < s.members.size() )
    {
      auto& m = s.members[ s.placed ];
      if( !placeMember( s, owner, *pZone, m ) )
      {
        if( s.attempts > placementLimit )
          fail( s, &owner, "cannot place " + m.name + " (" + std::to_string( s.placed ) + " of " + std::to_string( s.members.size() ) + " actors placed" + ( s.noSpawnSlot ? ", the observer has no free actor spawn slots)" : ")" ) );
        return false;
      }
      ++s.placed;
    }
    if( !s.readyAt )
      s.readyAt = tick + holdMs;
    if( tick < s.readyAt )
      return false;

    s.peakActors = std::max( s.peakActors, visibleActors( s, owner ) );
    if( s.peakActors != s.members.size() )
    {
      fail( s, &owner, "only " + std::to_string( s.peakActors ) + " of " + std::to_string( s.members.size() ) + " scripted actors are visible to the observer" );
      return false;
    }
    for( const auto& e : s.enemies )
    {
      if( !e.pEnemy || !owner.isInRangeSet( e.pEnemy ) )
      {
        if( tick > s.readyAt + 10000 )
          fail( s, &owner, "enemy is not visible to the observer" );
        return false;
      }
    }
    return true;
  }

  void publish( State& s, Entity::Player& owner, Member& m )
  {
    auto& nav = s.crowd->at( m.slot );
    Position position{};
    if( !nav.sample( Crowd::local( m.slot ), position ) )
      return;
    auto& actor = *m.c.pActor;
    const float distance = Common::Util::distance( actor.getPos(), position );
    if( distance <= 0.06f )
      return;
    auto packet = OfflinePartyDetail::moveCompanion( actor, position, nav.getSpeed( Crowd::local( m.slot ) ) );
    Common::Service< WorldServer >::ref().queueForPlayer( owner.getCharacterId(), packet );
    m.travelled += distance;
    ++s.moves;
  }

  void face( Entity::Player& owner, Member& m, const Position& point )
  {
    auto& actor = *m.c.pActor;
    actor.setRot( std::atan2( point.x - actor.getPos().x, point.z - actor.getPos().z ) );
    Common::Service< WorldServer >::ref().queueForPlayer( owner.getCharacterId(),
                                                          OfflinePartyDetail::moveCompanion( actor, actor.getPos(), 0.f ) );
  }

  void patrol( State& s, Member& m, uint64_t tick )
  {
    auto& nav = s.crowd->at( m.slot );
    const auto local = Crowd::local( m.slot );
    auto& actor = *m.c.pActor;
    if( tick >= m.checkAt )
    {
      // A mover that has not progressed for three seconds picks another route.
      if( m.checkAt && flat( actor.getPos(), m.checkPoint ) < 0.6f )
        m.deadline = 0;
      m.checkPoint = actor.getPos();
      m.checkAt = tick + 3000;
    }
    const bool arrived = m.deadline && flat( actor.getPos(), m.destination ) < 1.2f;
    if( m.deadline && !arrived && tick < m.deadline )
      return;
    nav.stop( local );
    m.deadline = 0;
    for( int attempt = 0; attempt < 6; ++attempt )
    {
      const auto raw = patrolPoint( s, m, m.waypoint++ );
      if( flat( actor.getPos(), raw ) < 6.f || inFight( s, raw ) )
        continue;
      if( nav.walkTo( local, raw, m.speed, m.destination ) )
      {
        m.deadline = tick + 25000;
        return;
      }
    }
  }

  bool fight( State& s, Entity::Player& owner, Member& m, Entity::BNpc& enemy, uint64_t tick )
  {
    auto& actor = *m.c.pActor;
    auto& nav = s.crowd->at( m.slot );
    const auto local = Crowd::local( m.slot );
    if( actor.hasAction() )
      return false;
    const auto job = static_cast< int >( actor.getClass() );
    const auto reach = std::min( Common::OfflineRoster::attackReach( job ), 18.f );
    if( !OfflinePartyDetail::inActionRange( actor, enemy, reach, nav ) )
    {
      // Match the party controller's combat approach: a valid walk target
      // alone does not ensure the combatant can see the target from it.
      ++m.approaches;
      nav.step( local, tick, owner.getPos(), enemy.getPos(), std::min( reach - 0.5f, 5.f ), m.destination,
                0, enemy.getRadius(), false, Action::Facing::Any, enemy.getRot(), false, enemy.getId() );
      return false;
    }

    nav.stop( local );
    if( actor.getStance() != Common::Stance::Active )
    {
      actor.setStance( Common::Stance::Active );
      actor.changeTarget( enemy.getId() );
      Network::Util::Packet::sendActorControl( owner, actor.getId(), Network::ActorControl::SetBattle, 1 );
    }
    const auto delta = enemy.getPos() - actor.getPos();
    actor.setRot( std::atan2( delta.x, delta.z ) );

    if( !Common::OfflineRoster::isCaster( job ) && tick >= m.c.nextSwing )
    {
      if( auto pWeapon = actor.getEquippedWeapon() )
      {
        actor.autoAttack( enemy.getAsChara() );
        m.c.nextSwing = tick + pWeapon->getDelay();
      }
    }
    if( tick < m.c.nextAction || actor.hasAction() || !enemy.isAlive() )
      return false;
    // Normal global cooldown rhythm: the recast of the selected action paces the next choice.
    m.c.nextAction = tick + 100;
    const auto action = CompanionCombat::selectAttack( actor, enemy, m.c.recasts, tick );
    if( !action )
      return false;
    auto pData = Common::Service< Data::ExdData >::ref().getRow< Excel::Action >( action );
    if( !pData || tick < m.c.recasts[ pData->data().RecastGroup ] )
      return false;
    if( !Common::Service< Manager::ActionMgr >::ref().handleTargetedAction( actor, action, enemy.getId(), 0 ) )
    {
      ++m.rejected;
      return false;
    }
    ++m.accepted;
    ++s.actions;
    const auto& data = pData->data();
    const auto category = static_cast< Common::ActionCategory >( data.Category );
    m.c.recasts[ data.RecastGroup ] = tick + Math::CalcStats::actionTimeMs( actor, category, data.RecastTime * 100 );
    return true;
  }

  // Cure the most wounded living party member of this group. Rate-limited so the healer also fights.
  bool heal( State& s, Entity::Player& owner, Member& m, uint64_t tick )
  {
    auto& actor = *m.c.pActor;
    if( tick < m.nextHeal || actor.hasAction() )
      return false;
    Entity::PlayerPtr target;
    unsigned lowest = 99;
    for( const auto& ally : s.members )
    {
      const auto& pAlly = ally.c.pActor;
      if( ally.role == Role::Mover || ally.group != m.group || !pAlly || !pAlly->isAlive() || !pAlly->getMaxHp() )
        continue;
      const auto percent = static_cast< unsigned >( 100ULL * pAlly->getHp() / pAlly->getMaxHp() );
      if( percent >= lowest || Common::Util::distance( actor.getPos(), pAlly->getPos() ) > 24.f )
        continue;
      target = pAlly;
      lowest = percent;
    }
    constexpr uint16_t cure = 120;
    if( !target || !CompanionCombat::ready( actor, cure, m.c.recasts, tick ) )
      return false;
    s.crowd->at( m.slot ).stop( Crowd::local( m.slot ) );
    face( owner, m, target->getPos() );
    if( !Common::Service< Manager::ActionMgr >::ref().handleTargetedAction( actor, cure, target->getId(), 0 ) )
    {
      ++m.rejected;
      return false;
    }
    ++m.accepted;
    ++s.actions;
    const auto row = Common::Service< Data::ExdData >::ref().getRow< Excel::Action >( cure );
    if( row )
      m.c.recasts[ row->data().RecastGroup ] = tick + row->data().RecastTime * 100;
    m.nextHeal = tick + 5000;
    m.c.nextAction = tick + 2500;
    return true;
  }

  void tickMember( State& s, Entity::Player& owner, Member& m, uint64_t tick )
  {
    auto& actor = *m.c.pActor;
    publish( s, owner, m );
    actor.update( tick );
    if( m.role == Role::Mover )
    {
      if( tick >= m.engageAt && actor.isAlive() )
        patrol( s, m, tick );
      return;
    }

    if( !actor.isAlive() )
    {
      auto& nav = s.crowd->at( m.slot );
      nav.stop( Crowd::local( m.slot ) );
      if( !m.deadSince )
      {
        m.deadSince = tick;
        m.c.cancelCast();
      }
      if( tick - m.deadSince >= reviveAfterMs )
      {
        m.c.clearEffects();
        actor.setStatus( Common::ActorStatus::Idle );
        actor.resetHp();
        actor.resetMp();
        actor.setTp( 1000 );
        Network::Util::Packet::sendActorControl( owner, actor.getId(), Network::ActorControl::SetStatus,
                                                 static_cast< uint8_t >( Common::ActorStatus::Idle ) );
        Network::Util::Packet::sendHudParam( actor );
        m.deadSince = 0;
      }
      return;
    }
    if( tick < m.engageAt )
      return;
    auto* pTarget = enemyOf( s, m.group );
    if( !pTarget || !pTarget->pEnemy || !pTarget->pEnemy->isAlive() )
      return;
    auto& enemy = *pTarget->pEnemy;

    // Recovery: an enemy that reset or dropped everyone is pulled again by a living fighter.
    if( tick >= pTarget->nextAggro )
    {
      pTarget->nextAggro = tick + 1000;
      if( !enemy.hateListHasActor( m.c.pActor ) && ( enemy.getState() != Entity::BNpcState::Combat || m.index == 0 ) )
        enemy.aggro( m.c.pActor );
    }
    if( m.role == Role::Healer && heal( s, owner, m, tick ) )
      return;
    fight( s, owner, m, enemy, tick );
  }

  void begin( State& s, Entity::Player& owner, uint64_t tick )
  {
    s.begun = true;
    s.beganTick = tick;
    s.territoryType = owner.getTerritoryTypeId();
    s.start = owner.getPos();
    s.position = s.start;
    const char* scenario = std::getenv( "XIV_OFFLINE_BENCHMARK" );
    const char* id = std::getenv( "XIV_OFFLINE_BENCHMARK_ID" );
    const char* dir = std::getenv( "XIV_OFFLINE_BENCHMARK_DIR" );
    s.scenarioText = scenario ? scenario : "";
    auto error = RendererBenchmark::parse( scenario, id, dir, s.config );
    if( error.empty() && s.config.characterId != owner.getCharacterId() )
      error = "benchmark character id does not match the logged-in character";
    if( error.empty() )
    {
      std::error_code ec;
      fs::create_directories( s.config.directory, ec );
      if( !fs::is_directory( s.config.directory, ec ) )
        error = "cannot use the benchmark directory";
      else if( fs::exists( s.config.directory / "start.signal", ec ) )
        error = "start.signal exists before the benchmark is ready";
    }
    if( !error.empty() )
    {
      // Report the failure only into a directory that was explicitly and absolutely named.
      if( s.config.directory.empty() && dir && *dir )
      {
        fs::path path( dir );
        if( path.is_absolute() )
          s.config.directory = path;
      }
      fail( s, nullptr, error );
      return;
    }
    s.plan = RendererBenchmark::plan( s.config.scenario );
    s.phase = Phase::Preparing;
    writeStatus( s, true );
  }

  void updateNavigation( State& s, Entity::Player& owner, uint64_t tick );

  void prepare( State& s, Entity::Player& owner, uint64_t tick )
  {
    s.territoryType = owner.getTerritoryTypeId();
    if( tick - s.beganTick > prepareTimeoutMs )
    {
      fail( s, &owner, "benchmark fixture was not ready after 120 seconds" );
      return;
    }
    const auto expected = expectedTerritory( s.config.scenario );
    if( owner.getTerritoryTypeId() != expected || owner.hasCondition( Common::PlayerCondition::BetweenAreas ) ||
        owner.isOccupiedByEvent() || !owner.isAlive() )
    {
      writeStatus( s, false );
      return;
    }
    if( !s.settleAt )
      s.settleAt = tick + settleMs;
    if( tick < s.settleAt )
      return;
    if( !s.initialized )
      s.start = owner.getPos();
    if( !build( s, owner, tick ) )
    {
      if( terminal( s ) )
        return;
      updateNavigation( s, owner, tick );
      writeStatus( s, false );
      return;
    }
    s.phase = Phase::Ready;
    writeStatus( s, true );
    Logger::info( "Renderer benchmark {} ready with {} scripted actors", s.scenarioText, s.peakActors );
  }

  void updateNavigation( State& s, Entity::Player& owner, uint64_t tick )
  {
    if( !s.crowd )
      return;
    std::vector< CompanionNavigation::Obstacle > obstacles{ { owner.getPos(), 0.4f } };
    for( const auto& e : s.enemies )
      if( e.pEnemy && e.pEnemy->isAlive() )
        obstacles.push_back( { e.pEnemy->getPos(), e.pEnemy->getRadius() } );
    for( auto& nav : s.crowd->navs )
      nav->update( tick, obstacles );
  }

  void run( State& s, Entity::Player& owner, uint64_t tick )
  {
    s.territoryType = owner.getTerritoryTypeId();
    const bool transition = s.config.scenario == Scenario::Transition;
    const auto elapsed = elapsedMs( s );

    if( transition && s.warpRequested && owner.getTerritoryTypeId() == gridaniaType )
    {
      if( !s.arrived )
      {
        // The old zone's actors are gone with the client's spawn table.
        s.arrived = true;
        retire( s, &owner );
      }
    }
    else if( owner.getTerritoryId() != s.territoryGuid && !( transition && s.warpRequested ) )
    {
      fail( s, &owner, "observer left the benchmark territory" );
      return;
    }
    if( !owner.isAlive() )
    {
      fail( s, &owner, "observer died" );
      return;
    }

    const auto& position = owner.getPos();
    s.position = position;
    if( !transition )
    {
      s.displacement = flat( position, s.start );
      s.maxDisplacement = std::max( s.maxDisplacement, s.displacement );
    }
    else
      s.displacement = flat( position, s.start );

    if( transition && !s.warpRequested && elapsed >= warpAfterMs )
    {
      s.warpRequested = true;
      Common::Service< Manager::WarpMgr >::ref().requestMoveTerritoryType(
              owner, Common::WARP_TYPE_NORMAL_POS, gridaniaType, { 73.17382f, -6.02972f, 99.95702f }, -0.295477f );
    }

    // A delayed update may wake well past the end of the run. Keep the
    // elapsed overshoot, but don't schedule another round of attacks.
    if( elapsed >= RendererBenchmark::windowMs )
    {
      finish( s, owner );
      return;
    }
    if( !s.arrived && !s.members.empty() )
    {
      for( const auto& m : s.members )
      {
        if( m.c.pActor && !owner.hasSpawnedActor( m.c.pActor->getId() ) )
        {
          if( !( transition && s.warpRequested ) )
          {
            fail( s, &owner, m.name + " disappeared from the observer's view" );
            return;
          }
        }
      }
      updateNavigation( s, owner, tick );
      for( auto& m : s.members )
        if( m.c.pActor )
          tickMember( s, owner, m, tick );
    }

    writeStatus( s, false );
  }

  void waitForStart( State& s, Entity::Player& owner, uint64_t tick )
  {
    s.territoryType = owner.getTerritoryTypeId();
    if( owner.getTerritoryId() != s.territoryGuid && s.territoryGuid )
    {
      fail( s, &owner, "observer left the benchmark territory before the start signal" );
      return;
    }
    updateNavigation( s, owner, tick );
    for( auto& m : s.members )
      if( m.c.pActor )
        m.c.pActor->update( tick );
    std::error_code ec;
    if( !fs::exists( s.config.directory / "start.signal", ec ) )
    {
      writeStatus( s, false );
      return;
    }
    s.phase = Phase::Running;
    s.runStart = Clock::now();
    s.start = owner.getPos();
    s.position = s.start;
    for( auto& m : s.members )
      m.engageAt = tick + m.index * staggerMs * ( m.role == Role::Mover ? 0 : 1 );
    writeStatus( s, true );
  }
}// namespace

const char* RendererBenchmark::name( Scenario scenario )
{
  switch( scenario )
  {
    case Scenario::Baseline:
      return "baseline";
    case Scenario::Field:
      return "field";
    case Scenario::CrowdedCity:
      return "crowded-city";
    case Scenario::Skirmish:
      return "skirmish";
    case Scenario::PartyBattle:
      return "party-battle";
    case Scenario::MassCombat:
      return "mass-combat";
    case Scenario::Traversal:
      return "traversal";
    case Scenario::CameraOrbit:
      return "camera-orbit";
    default:
      return "transition";
  }
}

bool RendererBenchmark::find( std::string_view text, Scenario& scenario )
{
  for( uint8_t i = 0; i <= static_cast< uint8_t >( Scenario::Transition ); ++i )
  {
    const auto candidate = static_cast< Scenario >( i );
    if( text == name( candidate ) )
    {
      scenario = candidate;
      return true;
    }
  }
  return false;
}

std::string RendererBenchmark::parse( const char* scenario, const char* id, const char* directory, Config& config )
{
  Scenario parsed{};
  if( !scenario || !find( scenario, parsed ) )
    return "unknown benchmark scenario";
  if( !id || !*id )
    return "missing benchmark character id";
  const std::string_view digits( id );
  if( digits.size() > 20 || !std::all_of( digits.begin(), digits.end(), []( char c ) { return c >= '0' && c <= '9'; } ) )
    return "benchmark character id must be decimal digits";
  uint64_t value{};
  const auto end = digits.data() + digits.size();
  const auto [ pointer, error ] = std::from_chars( digits.data(), end, value );
  if( error != std::errc{} || pointer != end || !value )
    return "invalid benchmark character id";
  if( !directory || !*directory )
    return "missing benchmark directory";
  fs::path path( directory );
  if( !path.is_absolute() )
    return "benchmark directory must be absolute";
  config.scenario = parsed;
  config.characterId = value;
  config.directory = path.lexically_normal();
  return {};
}

RendererBenchmark::Plan RendererBenchmark::plan( Scenario scenario )
{
  switch( scenario )
  {
    case Scenario::Baseline:
      return {};
    case Scenario::CrowdedCity:
      return { 24, 0, 0, 0, 8.f };
    case Scenario::Skirmish:
      return { 6, 4, 1, 1, 8.f };
    case Scenario::PartyBattle:
      return { 0, 4, 1, 1, 0.f };
    case Scenario::MassCombat:
      return { 0, 12, 3, 3, 0.f };
    case Scenario::Transition:
      return { 6, 0, 0, 0, 4.f };
    default:
      return { 6, 0, 0, 0, 8.f };
  }
}

std::string RendererBenchmark::shortfall( Scenario scenario, const Metrics& metrics )
{
  const auto planned = plan( scenario );
  const auto join = []( const std::vector< std::string >& names ) {
    std::string text;
    for( const auto& n : names )
      text += ( text.empty() ? "" : ", " ) + n;
    return text;
  };
  const uint32_t population = planned.movers + planned.fighters;
  if( metrics.actors < population )
    return "only " + std::to_string( metrics.actors ) + " of " + std::to_string( population ) + " scripted actors were visible";
  if( !metrics.stalled.empty() )
    return std::to_string( metrics.stalled.size() ) + " of " + std::to_string( planned.movers ) +
           " movers did not travel far enough: " + join( metrics.stalled );
  if( planned.fighters )
  {
    if( metrics.attackers < planned.fighters )
      return "only " + std::to_string( metrics.attackers ) + " of " + std::to_string( planned.fighters ) +
             " fighters landed a hit; missing: " + join( metrics.silent );
    const uint32_t minimum = planned.fighters * 3;
    if( metrics.impacts < minimum )
      return "only " + std::to_string( metrics.impacts ) + " hits landed, expected at least " + std::to_string( minimum );
    if( scenario == Scenario::PartyBattle && !metrics.unhealed.empty() )
      return "healer never restored hit points: " + join( metrics.unhealed );
  }
  if( scenario == Scenario::Traversal && metrics.maxDisplacement < traversalDistance )
    return "observer moved only " + std::to_string( static_cast< int >( metrics.maxDisplacement ) ) + " yalms, expected " +
           std::to_string( static_cast< int >( traversalDistance ) );
  if( scenario != Scenario::Traversal && scenario != Scenario::Transition && metrics.maxDisplacement > stillRadius )
    return "observer moved " + std::to_string( static_cast< int >( metrics.maxDisplacement ) ) + " yalms but had to stay still";
  if( scenario == Scenario::Transition && !metrics.arrived )
    return "observer did not arrive in New Gridania";
  return {};
}

std::string RendererBenchmark::statusJson( const Status& status )
{
  nlohmann::json json;
  json[ "scenario" ] = status.scenario;
  json[ "phase" ] = status.phase;
  json[ "elapsed_ms" ] = status.elapsedMs;
  json[ "actors" ] = status.actors;
  json[ "moves" ] = status.moves;
  json[ "actions" ] = status.actions;
  json[ "impacts" ] = status.impacts;
  json[ "attackers" ] = status.attackers;
  json[ "heals" ] = status.heals;
  for( const auto& m : status.fighters )
    json[ "fighters" ][ m.name ] = { { "hits", m.hits }, { "heals", m.heals }, { "accepted", m.accepted }, { "rejected", m.rejected }, { "approaches", m.approaches }, { "travel", m.travel } };
  json[ "territory" ] = status.territory;
  json[ "start" ] = { status.start[ 0 ], status.start[ 1 ], status.start[ 2 ] };
  json[ "position" ] = { status.position[ 0 ], status.position[ 1 ], status.position[ 2 ] };
  json[ "displacement" ] = status.displacement;
  if( status.phase == "failed" )
    json[ "error" ] = status.error.empty() ? std::string( "benchmark failed" ) : status.error;
  return json.dump();
}

Entity::PlayerPtr RendererBenchmark::createActor( Entity::Player& owner, uint32_t id, const std::string& name, uint8_t race,
                                                  uint8_t job, uint8_t level )
{
  return OfflineParty::createAdventurer( owner, id, name, race, job, level );
}

bool RendererBenchmark::reserved()
{
  static const bool value = Common::isOfflineSession() && std::getenv( "XIV_OFFLINE_BENCHMARK" ) != nullptr;
  return value;
}

bool RendererBenchmark::isActor( uint32_t id )
{
  return id >= firstActorId && id < firstActorId + maxActors && reserved();
}

void RendererBenchmark::update( Entity::Player& owner, uint64_t tickCount )
{
  if( !reserved() )
    return;
  auto& s = state();
  if( terminal( s ) )
    return;
  if( !s.begun )
  {
    begin( s, owner, tickCount );
    if( terminal( s ) )
      return;
  }
  if( owner.getCharacterId() != s.config.characterId )
    return;
  switch( s.phase )
  {
    case Phase::Preparing:
      prepare( s, owner, tickCount );
      break;
    case Phase::Ready:
      waitForStart( s, owner, tickCount );
      break;
    case Phase::Running:
      run( s, owner, tickCount );
      break;
    default:
      break;
  }
}

void RendererBenchmark::logout( Entity::Player& owner )
{
  if( !reserved() )
    return;
  auto& s = state();
  if( !s.begun || terminal( s ) || owner.getCharacterId() != s.config.characterId )
    return;
  fail( s, &owner, "observer logged out before the benchmark finished" );
}

void RendererBenchmark::addActionTargets( Entity::Chara& source, std::set< Entity::GameObjectPtr >& targets, bool includeSelf )
{
  if( !reserved() )
    return;
  auto& s = state();
  if( !active( s ) )
    return;
  if( auto* pMember = member( s, source.getId() ) )
  {
    if( pMember->role == Role::Mover )
      return;
    if( auto* pEnemy = enemyOf( s, pMember->group ); pEnemy && pEnemy->pEnemy && pEnemy->pEnemy->isAlive() )
      targets.insert( pEnemy->pEnemy );
    for( const auto& ally : s.members )
      if( ally.role != Role::Mover && ally.group == pMember->group && ally.c.pActor && ( includeSelf || &ally != pMember ) )
        targets.insert( ally.c.pActor );
    return;
  }
  if( !source.isBattleNpc() )
    return;
  for( auto& e : s.enemies )
  {
    if( e.pEnemy.get() != &source )
      continue;
    for( const auto& m : s.members )
      if( m.role != Role::Mover && m.group == e.group && m.c.pActor && e.pEnemy->hateListHasActor( m.c.pActor ) )
        targets.insert( m.c.pActor );
  }
}

bool RendererBenchmark::canResolveAction( Entity::Chara& source, Entity::Chara& target )
{
  auto& s = state();
  if( !active( s ) )
    return false;
  auto* pSource = member( s, source.getId() );
  auto* pTarget = member( s, target.getId() );
  if( pSource && pSource->role != Role::Mover )
  {
    if( pTarget )
      return pTarget->role != Role::Mover && pTarget->group == pSource->group;
    auto* pEnemy = enemyOf( s, pSource->group );
    return pEnemy && pEnemy->pEnemy.get() == &target;
  }
  if( !pSource && pTarget && pTarget->role != Role::Mover )
  {
    auto* pEnemy = enemyOf( s, pTarget->group );
    return pEnemy && pEnemy->pEnemy.get() == &source;
  }
  return false;
}

void RendererBenchmark::recordImpact( const Entity::Chara& source, const Entity::Chara& target, uint32_t damage, bool periodic )
{
  if( !reserved() || !damage )
    return;
  auto& s = state();
  if( !active( s ) )
    return;
  auto* pSource = member( s, source.getId() );
  if( !pSource || pSource->role == Role::Mover || pSource->c.pActor.get() != &source )
    return;
  auto* pEnemy = enemyOf( s, pSource->group );
  if( !pEnemy || pEnemy->pEnemy.get() != &target )
    return;
  ++pSource->hits;
  if( !periodic )
    ++s.impacts;
}

void RendererBenchmark::recordHeal( const Entity::Chara& source, uint32_t before, uint32_t after )
{
  if( !reserved() || after <= before )
    return;
  auto& s = state();
  if( !active( s ) )
    return;
  auto* pSource = member( s, source.getId() );
  if( !pSource || pSource->role == Role::Mover || pSource->c.pActor.get() != &source )
    return;
  ++pSource->heals;
  ++s.heals;
}
