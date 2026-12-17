#include "LivingWorld.h"
#include "OfflineParty.h"
#include "OfflinePartyInternal.h"
#include <nlohmann/json.hpp>
#include <Actor/BNpc.h>
#include <Actor/Player.h>
#include <Exd/ExdData.h>
#include <Logging/Logger.h>
#include <Manager/TerritoryMgr.h>
#include <Network/CommonActorControl.h>
#include <Network/PacketWrappers/ChatPacket.h>
#include <Network/PacketWrappers/PlayerSpawnPacket.h>
#include <Network/PacketWrappers/ModelEquipPacket.h>
#include <Network/Util/PacketUtil.h>
#include <Service.h>
#include <Territory/InstanceObjectCache.h>
#include <Territory/Territory.h>
#include <Util/UtilMath.h>
#include <WorldServer.h>
#include <datReader/DatCategories/bg/lgb.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <random>
#include <sstream>

using namespace Sapphire;
using namespace Sapphire::World;
using namespace Sapphire::Network::Packets::WorldPackets::Server;

namespace
{
  using Position = Common::Vector3;

  constexpr auto maxVisitors = Common::OfflineRoster::suggestions.size();
  constexpr uint32_t firstVisitorId = 0x1ffe0000;
  constexpr uint32_t journeysPerLevel = 12;

  struct Profile {
    std::string name;
    uint8_t race = 0;
    uint8_t job = 0;
    uint8_t level = 0;
    std::string greeting;
  };

  using Profiles = std::array< Profile, maxVisitors >;

  Profiles loadProfiles()
  {
    Profiles profiles;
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
        if( slot < 1 || slot > maxVisitors || !profiles[ slot - 1 ].name.empty() ||
            race < 1 || race > Common::OfflineRoster::races.size() || !OfflinePartyDetail::isCombat( job ) ||
            level < 1 || level > Common::MAX_PLAYER_LEVEL || !Common::OfflineRoster::validName( name ) ||
            greeting.size() > 255 )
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

  struct Traveller {
    Entity::PlayerPtr pActor;
    Position destination{};
    uint64_t nextAction = 0;
    uint64_t deadline = 0;
    bool greeted = false;
  };

  struct Population {
    uint32_t territory = 0;
    bool town = false;
    std::unique_ptr< CompanionNavigation > pNavigation;
    std::array< Traveller, maxVisitors > travellers{};
    std::array< uint32_t, maxVisitors > journeys{};
    std::vector< Position > landmarks;
    std::mt19937 random;
    uint64_t nextGreeting = 0;
    bool dirty = false;
  };

  // These actors have a spawn index only on the observing client. They never
  // register a session, claim a monster or keep an empty territory awake.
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

    state.pNavigation = std::make_unique< CompanionNavigation >( pZone->getNaviProvider() );
    state.random.seed( static_cast< uint32_t >( owner.getCharacterId() ^ tick ^ type ) );
    state.nextGreeting = tick + 5000;
    std::ifstream progress( progressPath( owner ) );
    for( auto& count : state.journeys )
    {
      if( !( progress >> count ) )
        break;
    }

    if( state.town )
    {
      auto& cache = Common::Service< InstanceObjectCache >::ref();
      if( auto pNpcs = cache.getAllENpc( type ) )
      {
        for( const auto& [ id, pNpc ] : *pNpcs )
        {
          const auto& pos = pNpc->header.Transformation.Translation;
          state.landmarks.push_back( { pos.x, pos.y, pos.z } );
        }
      }
    }
  }

  Position around( Population& state, const Position& center, float minRadius, float maxRadius )
  {
    const float angle = std::uniform_real_distribution< float >( 0.f, 6.2831853f )( state.random );
    const float radius = std::uniform_real_distribution< float >( minRadius, maxRadius )( state.random );
    return { center.x + radius * std::sin( angle ), center.y, center.z + radius * std::cos( angle ) };
  }

  bool plan( Population& state, size_t slot, const Position& origin, uint64_t tick )
  {
    auto& traveller = state.travellers[ slot ];
    const auto& from = traveller.pActor->getPos();
    const auto& leader = state.travellers[ slot - slot % 3 ];
    const bool follow = !state.town && slot % 3 && leader.pActor && leader.deadline;
    std::vector< Position > nearby;
    for( const auto& point : state.landmarks )
    {
      const auto distance = Common::Util::distance( from, point );
      if( distance > 6.f && distance < 30.f && Common::Util::distance( origin, point ) < 42.f )
        nearby.push_back( point );
    }

    for( size_t attempt = 0; attempt < 12; ++attempt )
    {
      Position point;
      if( follow && attempt < 8 )
        point = around( state, leader.destination, 1.6f, 4.f );
      else if( !nearby.empty() && attempt < 6 )
        point = around( state, nearby[ state.random() % nearby.size() ], 1.5f, 2.8f );
      else
        point = around( state, Common::Util::distance( from, origin ) > 30.f ? origin : from, 7.f, 21.f );

      if( Common::Util::distance( point, from ) < 4.f )
        continue;
      const float speed = state.town ? 1.8f + 0.15f * ( slot % 4 ) : 4.4f + 0.25f * ( slot % 3 );
      if( state.pNavigation->walkTo( slot, point, speed, traveller.destination ) )
      {
        traveller.deadline = tick + 30000;
        return true;
      }
    }
    return false;
  }
}// namespace

void LivingWorld::update( Entity::Player& owner, uint64_t tickCount )
{
  static const size_t population = []() -> size_t {
    const auto* value = std::getenv( "XIV_OFFLINE_POPULATION" );
    return value && value[ 0 ] >= '0' && value[ 0 ] <= '7' && !value[ 1 ] ? value[ 0 ] - '0' : 0;
  }();
  static const bool greetings = [] {
    const auto* value = std::getenv( "XIV_OFFLINE_GREETINGS" );
    return value && std::string( value ) == "true";
  }();
  if( population )
    simulate( owner, tickCount, population, greetings );
}

void LivingWorld::logout( Entity::Player& owner )
{
  auto it = populations.find( owner.getCharacterId() );
  if( it == populations.end() )
    return;

  for( const auto& traveller : it->second.travellers )
  {
    if( traveller.pActor )
      owner.freePlayerSpawnId( traveller.pActor->getId() );
  }
  save( owner, it->second );
  populations.erase( it );
}

Entity::PlayerPtr LivingWorld::visitor( const Entity::Player& owner, size_t slot )
{
  auto it = populations.find( owner.getCharacterId() );
  return it == populations.end() || slot >= maxVisitors ? nullptr : it->second.travellers[ slot ].pActor;
}

void LivingWorld::simulate( Entity::Player& owner, uint64_t tickCount, size_t population, bool greetings )
{
  auto it = populations.find( owner.getCharacterId() );
  if( it != populations.end() && ( !population || it->second.territory != owner.getTerritoryId() ) )
    logout( owner );
  if( !population || !owner.isConnected() || !owner.isLoadingComplete() )
    return;

  auto& state = populations[ owner.getCharacterId() ];
  if( !state.territory )
    enter( owner, state, tickCount );
  if( !state.pNavigation )
    return;

  const auto& origin = owner.getPos();
  auto& navigation = *state.pNavigation;
  std::vector< CompanionNavigation::Obstacle > obstacles{ { origin, 0.4f } };
  for( const auto& pMob : OfflineParty::nearbyEnemies( owner ) )
  {
    if( pMob && pMob->isAlive() && pMob->getTerritoryId() == state.territory )
      obstacles.push_back( { pMob->getPos(), pMob->getRadius() } );
  }
  navigation.update( tickCount, std::move( obstacles ) );

  static const auto profiles = loadProfiles();
  auto& server = Common::Service< WorldServer >::ref();
  for( size_t i = 0; i < std::min( population, profiles.size() ); ++i )
  {
    const auto& profile = profiles[ i ];
    if( profile.name.empty() )
      continue;

    auto& traveller = state.travellers[ i ];
    auto& pActor = traveller.pActor;
    Position position{};
    if( !pActor )
    {
      if( tickCount < traveller.nextAction )
        continue;

      traveller.nextAction = tickCount + 2000;
      const auto& leader = state.travellers[ i - i % 3 ];
      const bool grouped = !state.town && i % 3 && leader.pActor;
      bool placed = false;
      for( int attempt = 0; attempt < 16 && !placed; ++attempt )
      {
        const auto candidate = grouped ? around( state, leader.pActor->getPos(), 2.f, 5.f ) : around( state, origin, 9.f, 25.f );
        placed = navigation.place( i, origin, candidate, position );
      }
      if( !placed )
        continue;

      const auto level = std::min< uint32_t >( Common::MAX_PLAYER_LEVEL, profile.level + state.journeys[ i ] / journeysPerLevel );
      pActor = OfflineParty::createAdventurer( firstVisitorId + i, profile.name, profile.race, profile.job, level );
      pActor->setTerritoryId( state.territory );
      pActor->setTerritoryTypeId( owner.getTerritoryTypeId() );
      pActor->Chara::setPos( position, false );
      pActor->setRot( std::atan2( origin.x - position.x, origin.z - position.z ) );
      auto pSpawn = std::make_shared< PlayerSpawnPacket >( *pActor, owner );
      if( !owner.isActorSpawnIdValid( pSpawn->data().Index ) )
      {
        navigation.remove( i );
        pActor.reset();
        continue;
      }
      server.queueForPlayer( owner.getCharacterId(), pSpawn );
      traveller.nextAction = tickCount + 300 + 350 * i;
      continue;
    }

    if( !navigation.sample( i, position ) || Common::Util::distance( position, origin ) > 65.f )
    {
      owner.freePlayerSpawnId( pActor->getId() );
      navigation.remove( i );
      traveller = {};
      traveller.nextAction = tickCount + 2000 + state.random() % 6000;
      continue;
    }

    if( Common::Util::distance( pActor->getPos(), position ) > 0.06f )
    {
      auto packet = OfflinePartyDetail::moveCompanion( *pActor, position, navigation.getSpeed( i ) );
      server.queueForPlayer( owner.getCharacterId(), packet );
    }

    if( traveller.deadline )
    {
      const bool arrived = Common::Util::distance( position, traveller.destination ) < 1.f;
      if( !arrived && tickCount < traveller.deadline )
        continue;

      navigation.stop( i );
      traveller.deadline = 0;
      traveller.nextAction = tickCount + 2500 + state.random() % ( state.town ? 11000 : 4000 );
      if( arrived && !state.town && pActor->getLevel() < Common::MAX_PLAYER_LEVEL )
      {
        ++state.journeys[ i ];
        state.dirty = true;
        if( state.journeys[ i ] % journeysPerLevel == 0 )
        {
          const auto previous = pActor->getLevel();
          pActor->setLevel( previous + 1 );
          CompanionGear gear;
          OfflineParty::refreshStats( *pActor, gear );
          server.queueForPlayer( owner.getCharacterId(), std::make_shared< ModelEquipPacket >( *pActor ) );
          Network::Util::Packet::sendActorControl( owner, pActor->getId(), Network::ActorControl::LevelUpEffect,
                                                   profile.job, pActor->getLevel(), previous );
          save( owner, state );
        }
      }
    }

    if( greetings && !profile.greeting.empty() && !traveller.greeted && tickCount >= state.nextGreeting &&
        !owner.isInCombat() && !owner.isInCutscene() && owner.isAlive() &&
        Common::Util::distance( position, origin ) < 9.f && navigation.hasLineOfSight( position, origin ) )
    {
      traveller.greeted = true;
      state.nextGreeting = tickCount + 90000;
      traveller.nextAction = tickCount + 3000;
      Network::Util::Packet::sendActorControlTarget( owner, pActor->getId(), Network::ActorControl::Emote, 9, 0, 1, 0, owner.getId() );
      server.queueForPlayer( owner.getCharacterId(), std::make_shared< ChatPacket >( *pActor, Common::ChatType::Say, profile.greeting ) );
    }
    if( tickCount >= traveller.nextAction && !plan( state, i, origin, tickCount ) )
      traveller.nextAction = tickCount + 2500;
  }
}
