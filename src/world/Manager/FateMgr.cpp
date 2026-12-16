#include "FateMgr.h"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <random>

#include <Actor/EventObject.h>
#include <Actor/Player.h>
#include <Event/EventDefs.h>
#include <Manager/EventMgr.h>
#include <Manager/TerritoryMgr.h>
#include <Manager/MgrUtil.h>
#include <Manager/PlayerMgr.h>
#include <Network/CommonActorControl.h>
#include <Network/PacketDef/Zone/ServerZoneDef.h>
#include <Network/PacketWrappers/NpcSpawnPacket.h>
#include <Network/Util/PacketUtil.h>
#include <Util/Util.h>
#include <xiv_offline/OfflineParty.h>

using namespace Sapphire;
using namespace Sapphire::Network::ActorControl;
using namespace Sapphire::Network::Packets;
using namespace Sapphire::Network::Packets::WorldPackets::Server;
using namespace Sapphire::Network::Util::Packet;

namespace Sapphire::World::Manager
{
  FateMgr::FateMgr( Sapphire::Territory& territory ) : m_territory( territory )
  {
    const auto folder = "fates/" + territory.getInternalName() + "/";
    for( const auto& file : std::filesystem::directory_iterator( "data/encounterTimelines/" + folder ) )
    {
      if( file.path().extension() != ".json" )
        continue;

      try
      {
        std::ifstream input( file.path() );
        const auto data = nlohmann::json::parse( input );
        Fate fate{};
        fate.definition = Encounter::EncounterDefinition::parse( data, folder + file.path().stem().string() );
        const auto& config = data.at( "fate" );
        fate.syncLevel = config.at( "syncLevel" ).get< uint8_t >();
        fate.enabled = config.value( "enabled", true );
        fate.startLayout = config.value( "startLayout", 0u );
        fate.duration = config.at( "duration" ).get< uint32_t >();
        fate.cooldown = config.at( "cooldown" ).get< uint32_t >();
        fate.exp = config.at( "exp" ).get< uint32_t >();
        fate.gil = config.at( "gil" ).get< uint32_t >();
        fate.seals = config.at( "seals" ).get< uint32_t >();
        const auto& objective = data.at( "completion" );
        fate.goal = objective.at( "count" ).get< uint32_t >();
        fate.bossLayout = objective.value( "targetLayout", 0u );
        fate.protectLayout = objective.value( "protectLayout", 0u );
        if( objective.at( "type" ) == "deliverItems" )
        {
          auto& collection = fate.collection.emplace();
          collection.item = objective.at( "item" ).get< uint32_t >();
          collection.object = objective.at( "object" ).get< uint32_t >();
          collection.graceSeconds = objective.at( "graceSeconds" ).get< uint32_t >();
          const auto& dialogue = objective.at( "dialogue" );
          collection.intro = dialogue.at( "intro" ).get< uint32_t >();
          collection.request = dialogue.at( "request" ).get< uint32_t >();
          collection.empty = dialogue.at( "empty" ).get< uint32_t >();
          collection.extra = dialogue.at( "extra" ).get< uint32_t >();
          collection.complete = dialogue.at( "complete" ).get< uint32_t >();
          for( const auto& node : objective.at( "nodes" ) )
          {
            const auto& pos = node.at( "position" );
            collection.positions.emplace( node.at( "layoutId" ).get< uint32_t >(),
                                          Common::Vector3{ pos.at( 0 ).get< float >(), pos.at( 1 ).get< float >(), pos.at( 2 ).get< float >() } );
          }
        }
        const auto id = fate.definition.fateId;
        if( !id || !m_fates.emplace( id, std::move( fate ) ).second )
          throw std::invalid_argument( "Missing or duplicate FATE id" );
        for( const auto& actor : m_fates.at( id ).definition.participants )
          if( actor.reserveLayout )
            m_territory.reserveBNpcLayout( actor.layoutId );
      } catch( const std::exception& e )
      {
        Logger::error( "Cannot load FATE {}: {}", file.path().string(), e.what() );
      }
    }
    Logger::info( "Loaded {} FATEs for {}", m_fates.size(), territory.getInternalName() );
  }

  bool FateMgr::inRange( const Fate& fate, const Entity::Player& player )
  {
    const auto& pos = player.getPos();
    const auto& center = fate.definition.position;
    const auto& bounds = fate.definition.position2;
    return std::abs( pos.y - center.y ) <= bounds.y && std::hypot( pos.x - center.x, pos.z - center.z ) <= bounds.x;
  }

  bool FateMgr::eligible( const Fate& fate, uint64_t time ) const
  {
    if( !fate.enabled || fate.pEncounter || time < fate.nextStart )
      return false;
    const auto& center = fate.definition.position;
    for( const auto& [ id, other ] : m_fates )
    {
      if( !other.pEncounter )
        continue;
      const auto& pos = other.definition.position;
      if( std::hypot( pos.x - center.x, pos.z - center.z ) <= fate.definition.position2.x + other.definition.position2.x )
        return false;
    }
    return true;
  }

  void FateMgr::activate( Fate& fate, uint64_t time )
  {
    auto pEncounter = std::make_shared< Encounter::Encounter >( m_territory.shared_from_this(), nullptr, fate.definition );
    // Announce the context before the timeline pushes any actors to nearby players.
    for( const auto& [ playerId, pPlayer ] : m_territory.getPlayers() )
      updatePlayer( fate, *pPlayer );
    pEncounter->init();
    fate.pEncounter = std::move( pEncounter );
    fate.started = time;
    fate.startEpoch = 0;
    fate.status = Common::FateStatus::Preparing;
    fate.finished = 0;
    fate.failed = false;
    fate.progress = 0;
    fate.completed = 0;
    if( !fate.startLayout )
      start( fate, time );
  }

  void FateMgr::start( Fate& fate, uint64_t time )
  {
    if( fate.status != Common::FateStatus::Preparing )
      return;

    fate.started = time;
    fate.startEpoch = Common::Util::getTimeSeconds();
    fate.status = Common::FateStatus::Active;
    fate.pEncounter->update( time );
    Logger::info( "FATE {} ({}) started for {} seconds", fate.definition.fateId, fate.definition.name, fate.duration );
    if( fate.collection )
    {
      auto& collection = *fate.collection;
      for( const auto& [ layout, pos ] : collection.positions )
      {
        auto pObject = Entity::make_EventObject( m_territory.getNextEObjId(), collection.object, 0, layout, 0, pos, 0.f, "", 0 );
        pObject->setFateId( fate.definition.fateId );
        pObject->setScale( 1.f );
        collection.objects.emplace( pObject->getId(), pObject );
        m_territory.addEObj( pObject );
      }
    }
    for( const auto& [ id, pPlayer ] : m_territory.getPlayers() )
      if( fate.initialized.count( id ) )
        sendContext( fate, *pPlayer );
  }

  static auto makeFateProgressPacket( uint32_t playerId, uint16_t fateId, uint8_t progress )
  {
    auto pPacket = makeZonePacket< FFXIVIpcFateContextWork >( playerId );
    pPacket->data() = {};
    pPacket->data().fateId = fateId;
    pPacket->data().progress = progress;
    return pPacket;
  }

  static void sendFateProgress( Entity::Player& player, uint16_t fateId, uint8_t progress )
  {
    // Control 155 updates the cached percentage. The 3.3 client refreshes
    // the active duty objective when it receives the context work packet.
    sendActorControlSelf( player, player.getId(), SetFateProgress, fateId, progress );
    server().queueForPlayer( player.getCharacterId(), makeFateProgressPacket( player.getId(), fateId, progress ) );
  }

  void FateMgr::update( uint64_t time )
  {
    if( time < m_nextUpdate )
      return;
    m_nextUpdate = time + 250;
    const auto& players = m_territory.getPlayers();
    if( players.empty() )
      return;

    size_t active = 0;
    for( auto& [ id, fate ] : m_fates )
    {
      if( !fate.pEncounter )
        continue;
      if( fate.finished )
      {
        if( time >= fate.finished + 5000 )
          remove( fate );
        continue;
      }

      const auto deadline = fate.collection ? fate.collection->deadline : 0;
      const bool expired = deadline ? time >= deadline : time >= fate.started + fate.duration * 1000ULL;
      if( fate.failed || ( !fate.collection && fate.completed >= fate.goal ) || expired )
      {
        const bool success = !fate.failed && fate.completed >= fate.goal;
        finish( fate, time, success );
        if( !success )
          remove( fate );
        continue;
      }

      ++active;
      if( fate.status == Common::FateStatus::Preparing )
      {
        for( const auto& [ playerId, pPlayer ] : players )
        {
          updatePlayer( fate, *pPlayer );
          if( !fate.collection && fate.initialized.count( playerId ) && pPlayer->isAlive() && inRange( fate, *pPlayer ) )
          {
            start( fate, time );
            break;
          }
        }
        continue;
      }

      if( !deadline )
        fate.pEncounter->update( time );
      if( fate.bossLayout )
      {
        if( auto pBoss = fate.pEncounter->getBNpc( fate.bossLayout ); pBoss && pBoss->isAlive() )
        {
          const auto progress = static_cast< uint8_t >( 100 - std::clamp( pBoss->getHpPercent(), 1u, 100u ) );
          if( progress != fate.progress )
          {
            fate.progress = progress;
            for( const auto& [ playerId, pPlayer ] : players )
              if( fate.initialized.count( playerId ) )
                sendFateProgress( *pPlayer, id, progress );
          }
        }
      }
      for( const auto& [ playerId, pPlayer ] : players )
        updatePlayer( fate, *pPlayer );
    }

    if( time < m_nextRoll || active >= 4 )
      return;
    m_nextRoll = time + 20000;
    std::vector< Fate* > candidates;
    std::vector< Fate* > nearbyLevels;
    for( auto& [ id, fate ] : m_fates )
    {
      if( !eligible( fate, time ) )
        continue;
      candidates.push_back( &fate );
      if( !active && std::any_of( players.begin(), players.end(), [ & ]( const auto& entry ) {
            const auto level = entry.second->getLevel();
            return fate.definition.fateLevel <= level + 5 && level <= fate.syncLevel;
          } ) )
        nearbyLevels.push_back( &fate );
    }
    if( !nearbyLevels.empty() )
      candidates.swap( nearbyLevels );
    if( candidates.empty() )
      return;

    static thread_local std::mt19937 rng{ std::random_device{}() };
    auto& fate = *candidates[ std::uniform_int_distribution< size_t >( 0, candidates.size() - 1 )( rng ) ];
    try
    {
      activate( fate, time );
    } catch( const std::exception& e )
    {
      remove( fate );
      fate.nextStart = time + fate.cooldown * 1000ULL;
      Logger::error( "Cannot start FATE {}: {}", fate.definition.key, e.what() );
      return;
    }
  }

  void FateMgr::sendContext( const Fate& fate, Entity::Player& player ) const
  {
    const auto id = fate.definition.fateId;
    const auto& center = fate.definition.position;
    const auto& bounds = fate.definition.position2;
    auto pRange = makeZonePacket< FFXIVIpcFateActiveRange >( player.getId() );
    auto& range = pRange->data();
    range = {};
    range.fateId = id;
    range.actorId = Common::INVALID_GAME_OBJECT_ID;
    range.radius = static_cast< uint16_t >( std::lround( bounds.x * 100 ) );
    range.height = static_cast< uint16_t >( std::lround( bounds.y * 100 ) );
    range.position[ 0 ] = std::lround( center.x * 100 );
    range.position[ 1 ] = std::lround( center.y * 100 );
    range.position[ 2 ] = std::lround( center.z * 100 );
    server().queueForPlayer( player.getCharacterId(), pRange );

    auto pTime = makeZonePacket< FFXIVIpcFateSyncLimitTime >( player.getId() );
    pTime->data() = {};
    pTime->data().fateId = id;
    pTime->data().start = fate.startEpoch;
    pTime->data().duration = fate.startEpoch ? fate.duration : 0;
    if( fate.collection && fate.collection->deadline )
      pTime->data().duration = fate.collection->graceSeconds;
    server().queueForPlayer( player.getCharacterId(), pTime );

    sendActorControlSelf( player, player.getId(), SetFateState, id, static_cast< uint8_t >( fate.status ) );
    sendFateProgress( player, id, fate.progress );
    if( fate.collection )
    {
      sendInventory( fate, player );
      if( auto pNpc = fate.pEncounter->getBNpc( fate.startLayout ) )
      {
        sendActorControlSelf( player, player.getId(), RegisterFateActor, pNpc->getId(), 3 );
        const bool waiting = fate.status == Common::FateStatus::Preparing;
        sendActorControlSelf( player, player.getId(), SetFateMotivationNpc, id, waiting ? pNpc->getId() : Common::INVALID_GAME_OBJECT_ID );
        sendActorControlSelf( player, player.getId(), SetFateObjectiveNpc, id, waiting ? Common::INVALID_GAME_OBJECT_ID : pNpc->getId() );
      }
    }
  }

  void FateMgr::handleCommand( Entity::Player& player, uint16_t command, uint32_t id, uint32_t value )
  {
    if( command == PacketCommand::FATE_INIT_CHARACTER_RETURN )
    {
      auto pNpc = m_territory.getActiveBNpcByEntityId( id );
      if( !pNpc )
        return;
      auto it = m_fates.find( pNpc->getFateId() );
      if( it != m_fates.end() && it->second.collection && it->second.initialized.count( player.getId() ) &&
          !it->second.finished && pNpc->getLayoutId() == it->second.startLayout )
        sendActorControlSelf( player, player.getId(), RegisterFateActor, id, 3 );
      return;
    }
    if( !id || id > UINT16_MAX )
      return;
    auto it = m_fates.find( static_cast< uint16_t >( id ) );
    if( it == m_fates.end() )
      return;

    auto& fate = it->second;
    if( !fate.pEncounter || fate.finished || !fate.announced.count( player.getId() ) )
      return;
    if( command == PacketCommand::FATE_INIT_RETURN || command == PacketCommand::FATE_SYNC_CONTEXT_WORK )
    {
      fate.initialized.insert( player.getId() );
      sendContext( fate, player );
      updatePlayer( fate, player );
    }
    else if( command == PacketCommand::FATE_START && fate.status == Common::FateStatus::Preparing &&
             fate.initialized.count( player.getId() ) && player.isAlive() )
    {
      auto pNpc = fate.pEncounter->getBNpc( fate.startLayout );
      if( pNpc && pNpc->getId() == value && pNpc->isAlive() && Common::Util::distance( player.getPos(), pNpc->getPos() ) <= 6.f )
        start( fate, Common::Util::getTimeMs() );
    }
    else if( command == PacketCommand::FATE_LEVEL_SYNC && fate.initialized.count( player.getId() ) )
    {
      if( value == 1 && inRange( fate, player ) && player.getLevel() > fate.syncLevel && !player.getLevelSync() && !player.getFateId() )
        setParticipation( player, it->first, fate.syncLevel );
      else if( !value && player.getFateId() == id && fate.synced.count( player.getId() ) )
        setParticipation( player, 0, 0 );
    }
  }

  void FateMgr::updatePlayer( Fate& fate, Entity::Player& player )
  {
    if( !player.isLoadingComplete() || OfflineParty::isCompanion( player.getId() ) )
      return;
    const auto id = fate.definition.fateId;
    if( m_directorPlayers.insert( player.getId() ).second )
      sendActorControlSelf( player, player.getId(), DirectorInit, Common::FATE_DIRECTOR_ID, UINT16_MAX );
    if( fate.announced.insert( player.getId() ).second )
      sendActorControlSelf( player, player.getId(), CreateFate, id );
    if( !fate.initialized.count( player.getId() ) )
      return;

    if( player.getFateId() == id )
    {
      if( !inRange( fate, player ) || player.getEffectiveLevel() > fate.syncLevel )
        setParticipation( player, 0, 0 );
    }
    else if( !player.getFateId() && player.getLevel() <= fate.syncLevel && inRange( fate, player ) )
      setParticipation( player, id, 0 );
  }

  void FateMgr::setParticipation( Entity::Player& player, uint16_t id, uint8_t syncLevel )
  {
    const auto previous = player.getFateId();
    if( previous == id )
      return;

    bool changeSync = false;
    if( previous )
    {
      auto& fate = m_fates.at( previous );
      changeSync = fate.synced.erase( player.getId() ) && player.getLevelSync() == fate.syncLevel;
      for( const auto& [ entityId, pNpc ] : m_territory.getBNpcs() )
      {
        if( pNpc->getFateId() != previous )
          continue;
        for( const auto& pTarget : pNpc->getHateList() )
        {
          auto pMember = pTarget->getAsPlayer();
          if( pMember && ( pMember->getId() == player.getId() ||
                           ( player.getPartyId() && OfflineParty::isCompanion( pMember->getId() ) && pMember->getPartyId() == player.getPartyId() ) ) )
            pNpc->hateListRemove( pTarget );
        }
      }
    }
    player.setFateId( id );
    if( syncLevel )
    {
      m_fates.at( id ).synced.insert( player.getId() );
      changeSync = true;
    }
    if( changeSync )
    {
      player.setLevelSync( syncLevel );
      player.calculateStats();
      sendActorControlSelf( player, player.getId(), SetLevelSync, syncLevel, player.getId() );
      sendBaseParams( player );
      sendStatusUpdate( player );
      sendHudParam( player );
    }
    OfflineParty::syncLevels( player );
  }

  void FateMgr::sendInventory( const Fate& fate, Entity::Player& player )
  {
    const auto& inventory = fate.collection->inventory;
    auto it = inventory.find( player.getId() );
    auto pPacket = makeZonePacket< FFXIVIpcFatePcWork >( player.getId() );
    pPacket->data().fateId = fate.definition.fateId;
    pPacket->data().itemCount = it == inventory.end() ? 0 : it->second.count;
    server().queueForPlayer( player.getCharacterId(), pPacket );
  }

  bool FateMgr::receiveItem( Fate& fate, Entity::Player& player )
  {
    auto& inventory = fate.collection->inventory[ player.getId() ];
    if( inventory.count >= 99 || !player.isAlive() || fate.collection->deadline )
      return false;

    ++inventory.count;
    sendInventory( fate, player );
    sendActorControlSelf( player, player.getId(), ObtainFateItem, fate.collection->item, 1 );
    return true;
  }

  void FateMgr::collect( Entity::Player& player, uint32_t actorId )
  {
    auto it = m_fates.find( player.getFateId() );
    if( it == m_fates.end() )
      return;
    auto& fate = it->second;
    if( !fate.collection || fate.status != Common::FateStatus::Active || !fate.initialized.count( player.getId() ) ||
        !inRange( fate, player ) || Common::Util::getTimeMs() >= fate.started + fate.duration * 1000ULL )
      return;

    auto& collection = *fate.collection;
    auto node = collection.objects.find( actorId );
    if( node == collection.objects.end() || Common::Util::distance( player.getPos(), node->second->getPos() ) > 6.f )
      return;

    // The client keeps the last three accessed entity IDs unavailable per player.
    auto& recent = collection.inventory[ player.getId() ].recent;
    if( std::find( recent.begin(), recent.end(), actorId ) != recent.end() || !receiveItem( fate, player ) )
      return;
    if( recent.size() == 3 )
      recent.pop_front();
    recent.push_back( actorId );
    auto pPacket = makeZonePacket< FFXIVIpcFateAccessCollectionEventObject >( player.getId() );
    pPacket->data().fateId = fate.definition.fateId;
    pPacket->data().entityId = actorId;
    server().queueForPlayer( player.getCharacterId(), pPacket );
  }

  void FateMgr::interact( Entity::Player& player )
  {
    // The offline shortcut still requires the player to confirm the normal NPC dialogue.
    if( !player.isAlive() || player.getEventCount() )
      return;
    auto& eventMgr = Common::Service< EventMgr >::ref();
    for( const auto& [ id, fate ] : m_fates )
    {
      if( !fate.collection || !fate.pEncounter || fate.finished || !fate.initialized.count( player.getId() ) || !inRange( fate, player ) )
        continue;

      auto pNpc = fate.pEncounter->getBNpc( fate.startLayout );
      if( !pNpc || !pNpc->isAlive() || Common::Util::distance( player.getPos(), pNpc->getPos() ) > 6.f )
        continue;
      eventMgr.eventStart( player, pNpc->getId(), Common::FATE_DIRECTOR_ID, Event::EventHandler::Talk, 0, 0 );
      onTalk( player, pNpc->getId() );
      eventMgr.checkEvent( player, Common::FATE_DIRECTOR_ID );
      return;
    }
    sendChat( player, Common::ChatType::SystemMessage, "Move closer to the FATE collector." );
  }

  void FateMgr::onTalk( Entity::Player& player, uint32_t actorId )
  {
    auto it = m_fates.find( player.getFateId() );
    if( !player.isAlive() )
      return;

    // A higher-level player can accept the introduction before level sync becomes available.
    if( !player.getFateId() )
    {
      auto pNpc = m_territory.getActiveBNpcByEntityId( actorId );
      if( !pNpc )
        return;
      it = m_fates.find( pNpc->getFateId() );
      if( it == m_fates.end() || it->second.status != Common::FateStatus::Preparing )
        return;
    }
    if( it == m_fates.end() )
      return;
    auto& fate = it->second;
    if( !fate.pEncounter || !fate.collection || fate.finished || !fate.initialized.count( player.getId() ) ||
        !inRange( fate, player ) )
      return;

    auto& eventMgr = Common::Service< EventMgr >::ref();
    const auto id = fate.definition.fateId;
    auto& collection = *fate.collection;
    auto pNpc = fate.pEncounter->getBNpc( fate.startLayout );
    if( pNpc && pNpc->getId() == actorId && pNpc->isAlive() && Common::Util::distance( player.getPos(), pNpc->getPos() ) <= 6.f )
    {
      if( fate.status == Common::FateStatus::Preparing )
      {
        eventMgr.playScene( player, Common::FATE_DIRECTOR_ID, 3, HIDE_HOTBAR, { id, collection.intro } );
        return;
      }

      const bool hasItems = collection.inventory[ player.getId() ].count != 0;
      const auto request = collection.deadline ? collection.extra : collection.request;
      const auto empty = collection.deadline ? collection.complete : collection.empty;
      eventMgr.playScene( player, Common::FATE_DIRECTOR_ID, hasItems ? 2 : 1, HIDE_HOTBAR, { id, hasItems ? request : empty } );
      return;
    }

    auto node = collection.objects.find( actorId );
    if( node == collection.objects.end() || collection.deadline || Common::Util::distance( player.getPos(), node->second->getPos() ) > 6.f )
      return;

    eventMgr.playScene( player, Common::FATE_DIRECTOR_ID, 4, NO_DEFAULT_CAMERA, { id, 0 },
                         [ id ]( Entity::Player& actor, const Event::SceneResult& result ) {
      if( result.sceneId != 4 || result.errorCode || ( result.numOfResults && result.getResult( 0 ) ) || actor.getFateId() != id )
        return;
      auto pZone = Common::Service< TerritoryMgr >::ref().getTerritoryByGuId( actor.getTerritoryId() );
      if( pZone && pZone->getFateMgr() )
        pZone->getFateMgr()->collect( actor, static_cast< uint32_t >( result.actorId ) );
    } );
  }

  void FateMgr::onYield( Entity::Player& player, uint16_t scene, uint8_t resumeId, uint8_t count, const std::vector< uint32_t >& results )
  {
    auto pEvent = player.getEvent( Common::FATE_DIRECTOR_ID );
    if( !pEvent || !pEvent->hasPlayedScene() || !pEvent->getScenePlayParams()->getParams( scene ) )
      return;

    // A request scene yields one item ID and quantity. Consume the request once,
    // even if the player moved away or the event ended with the window open.
    pEvent->getScenePlayParams()->params.erase( scene );
    auto& eventMgr = Common::Service< EventMgr >::ref();
    auto it = m_fates.find( player.getFateId() );
    if( scene == 2 && !resumeId && count == 2 && results.size() >= 2 && results[ 1 ] && it != m_fates.end() )
    {
      auto& fate = it->second;
      const auto now = Common::Util::getTimeMs();
      if( fate.collection && fate.status == Common::FateStatus::Active && fate.initialized.count( player.getId() ) &&
          player.isAlive() && inRange( fate, player ) && results[ 0 ] == fate.collection->item &&
          results[ 1 ] <= fate.collection->inventory[ player.getId() ].count &&
          now < ( fate.collection->deadline ? fate.collection->deadline : fate.started + fate.duration * 1000ULL ) )
      {
        auto pNpc = fate.pEncounter->getBNpc( fate.startLayout );
        if( pNpc && pNpc->getId() == static_cast< uint32_t >( pEvent->getActorId() ) && pNpc->isAlive() &&
            Common::Util::distance( player.getPos(), pNpc->getPos() ) <= 6.f )
        {
          deliver( fate, player, results[ 1 ] );
          eventMgr.resumeScene( player, Common::FATE_DIRECTOR_ID, scene, 0, {} );
          return;
        }
      }
    }
    eventMgr.resumeScene( player, Common::FATE_DIRECTOR_ID, scene, 1, {} );
  }

  void FateMgr::deliver( Fate& fate, Entity::Player& player, uint32_t quantity )
  {
    auto& collection = *fate.collection;
    collection.inventory[ player.getId() ].count -= static_cast< uint8_t >( quantity );
    sendInventory( fate, player );
    fate.credit[ player.getId() ] += quantity;
    if( collection.deadline )
      return;

    fate.completed += std::min( quantity, fate.goal - fate.completed );
    fate.progress = static_cast< uint8_t >( 100ULL * fate.completed / fate.goal );
    if( fate.completed == fate.goal )
    {
      collection.deadline = Common::Util::getTimeMs() + collection.graceSeconds * 1000ULL;
      fate.startEpoch = Common::Util::getTimeSeconds();
    }
    for( const auto& [ id, pPlayer ] : m_territory.getPlayers() )
    {
      if( !fate.initialized.count( id ) )
        continue;
      if( collection.deadline )
        sendContext( fate, *pPlayer );
      else
        sendFateProgress( *pPlayer, fate.definition.fateId, fate.progress );
    }
  }

  void FateMgr::clearCollection( Fate& fate )
  {
    if( !fate.collection )
      return;
    auto& collection = *fate.collection;
    collection.inventory.clear();
    collection.deadline = 0;
    for( auto& [ id, pObject ] : collection.objects )
      m_territory.removeActor( pObject );
    collection.objects.clear();
  }

  void FateMgr::onDeath( Entity::BNpc& npc )
  {
    auto it = m_fates.find( npc.getFateId() );
    if( it == m_fates.end() )
      return;
    auto& fate = it->second;
    if( !fate.pEncounter || fate.finished || fate.failed || fate.completed >= fate.goal )
      return;
    if( fate.protectLayout && npc.getLayoutId() == fate.protectLayout )
    {
      fate.failed = true;
      return;
    }
    if( npc.getBNpcType() == Common::BNpcType::Friendly || ( fate.bossLayout && npc.getLayoutId() != fate.bossLayout ) )
      return;

    if( fate.status != Common::FateStatus::Active )
      return;
    fate.pEncounter->onParticipantDefeated( npc );
    if( !fate.collection )
    {
      ++fate.completed;
      fate.progress = static_cast< uint8_t >( 100ULL * fate.completed / fate.goal );
    }
    const auto targets = npc.getHateList();
    for( const auto& [ id, pPlayer ] : m_territory.getPlayers() )
    {
      if( !fate.initialized.count( id ) )
        continue;
      if( !fate.collection )
        sendFateProgress( *pPlayer, it->first, fate.progress );
      if( pPlayer->getFateId() != it->first || !inRange( fate, *pPlayer ) )
        continue;
      for( const auto& pTarget : targets )
      {
        auto pMember = pTarget->getAsPlayer();
        if( pMember && pMember->getFateId() == it->first &&
            ( pMember == pPlayer || ( pPlayer->getPartyId() && pMember->getPartyId() == pPlayer->getPartyId() ) ) )
        {
          if( fate.collection )
            receiveItem( fate, *pPlayer );
          else
            ++fate.credit[ id ];
          break;
        }
      }
    }
  }

  void FateMgr::reward( const Fate& fate, Entity::Player& player, uint32_t credit )
  {
    if( !credit )
      return;

    // The client indexes its results as gold, silver and bronze, starting at zero.
    const uint8_t rank = credit * 2ULL >= fate.goal ? 0 : credit * 4ULL >= fate.goal ? 1
                                                                                     : 2;
    const auto scale = [ rank ]( uint32_t amount ) {
      const auto percent = rank == 0 ? 100u : rank == 1 ? 60u
                                                        : 30u;
      return static_cast< uint32_t >( static_cast< uint64_t >( amount ) * percent / 100 );
    };
    auto pPacket = makeZonePacket< FFXIVIpcFateReward >( player.getId() );
    auto& result = pPacket->data();
    result = {};
    result.fateId = fate.definition.fateId;
    result.flags = 1;
    result.rank = rank;
    const auto exp = scale( fate.exp );
    result.exp = playerMgr().onGainExp( player, exp );
    OfflineParty::creditFate( player, exp );
    auto award = [ & ]( Common::CurrencyType type, uint32_t amount ) -> uint32_t {
      if( !amount )
        return 0;
      const auto before = player.getCurrency( type );
      player.addCurrency( type, amount );
      return player.getCurrency( type ) - before;
    };
    result.gil = award( Common::CurrencyType::Gil, scale( fate.gil ) );
    const auto gc = player.getGc();
    if( gc >= 1 && gc <= 3 )
    {
      static const Common::CurrencyType seals[] = { Common::CurrencyType::StormSeal, Common::CurrencyType::SerpentSeal, Common::CurrencyType::FlameSeal };
      result.seals = award( seals[ gc - 1 ], scale( fate.seals ) );
    }
    server().queueForPlayer( player.getCharacterId(), pPacket );
  }

  void FateMgr::finish( Fate& fate, uint64_t time, bool success )
  {
    if( fate.finished )
      return;
    fate.finished = time;
    fate.nextStart = time + fate.cooldown * 1000ULL;
    fate.status = success ? Common::FateStatus::Completed : Common::FateStatus::Inactive;
    clearCollection( fate );
    for( const auto& [ id, pPlayer ] : m_territory.getPlayers() )
    {
      if( fate.initialized.count( id ) )
      {
        if( fate.collection )
        {
          sendInventory( fate, *pPlayer );
          if( auto pNpc = fate.pEncounter->getBNpc( fate.startLayout ) )
            sendActorControlSelf( *pPlayer, id, UnregisterFateActor, pNpc->getId() );
        }
        sendActorControlSelf( *pPlayer, id, SetFateState, fate.definition.fateId, static_cast< uint8_t >( fate.status ) );
      }
      if( pPlayer->getFateId() != fate.definition.fateId )
        continue;
      if( success && inRange( fate, *pPlayer ) )
        reward( fate, *pPlayer, fate.credit[ id ] );
      setParticipation( *pPlayer, 0, 0 );
    }
    fate.pEncounter->removeBNpcs( true );
  }

  void FateMgr::removeContext( Fate& fate, Entity::Player& player )
  {
    // Even a pending FATE_INIT_RETURN has a client context after CreateFate.
    if( fate.announced.erase( player.getId() ) )
      sendActorControlSelf( player, player.getId(), RemoveFate, fate.definition.fateId );
    fate.initialized.erase( player.getId() );
  }

  void FateMgr::remove( Fate& fate )
  {
    for( const auto& [ id, pPlayer ] : m_territory.getPlayers() )
      removeContext( fate, *pPlayer );
    clearCollection( fate );
    Logger::info( "FATE {} ({}) removed at {}%", fate.definition.fateId, fate.definition.name, fate.progress );
    fate.pEncounter.reset();
    fate.status = Common::FateStatus::Inactive;
    fate.announced.clear();
    fate.initialized.clear();
    fate.synced.clear();
    fate.credit.clear();
  }

  void FateMgr::clearPlayer( Entity::Player& player )
  {
    if( !m_directorPlayers.erase( player.getId() ) )
      return;

    setParticipation( player, 0, 0 );
    for( auto& [ id, fate ] : m_fates )
    {
      removeContext( fate, player );
      fate.credit.erase( player.getId() );
      if( fate.collection )
        fate.collection->inventory.erase( player.getId() );
    }

    // The 3.3 client's current FATE writes its timer to the director every frame.
    sendActorControlSelf( player, player.getId(), DirectorClear, Common::FATE_DIRECTOR_ID );
  }

  void FateMgr::leave( Entity::Player& player )
  {
    clearPlayer( player );
    if( m_territory.getPlayers().size() != 1 )
      return;

    for( auto& [ id, fate ] : m_fates )
      if( fate.pEncounter )
        remove( fate );
    m_nextRoll = 0;
  }

  bool FateMgr::smokeTest( Sapphire::Territory& territory )
  {
    auto pMgr = territory.getFateMgr();
    if( !pMgr || pMgr->m_fates.size() != 24 || !territory.getPlayers().empty() )
    {
      Logger::error( "Expected 24 Central Shroud FATEs in an empty zone" );
      return false;
    }

    // The test player has no main hand, so calculateStats skips HP and MP.
    struct TestPlayer : Entity::Player
    {
      TestPlayer()
      {
        m_hp = m_maxHp = 100;
        m_mp = m_maxMp = 100;
        m_tp = 1000;
      }
    };
    auto pPlayer = std::make_shared< TestPlayer >();
    pPlayer->setId( 0x10000123 );
    pPlayer->setTerritoryId( territory.getGuId() );
    const auto now = Common::Util::getTimeMs();
    const auto baseline = territory.getBNpcs().size();
    for( auto& [ id, fate ] : pMgr->m_fates )
    {
      Logger::debug( "Testing FATE {} ({})", id, fate.definition.name );
      pMgr->activate( fate, now );
      auto actors = [ & ] {
        std::vector< Entity::BNpcPtr > result;
        for( const auto& [ entityId, pNpc ] : territory.getBNpcs() )
          if( pNpc->getFateId() == id )
            result.push_back( pNpc );
        return result;
      };
      if( fate.startLayout )
      {
        if( fate.status != Common::FateStatus::Preparing || fate.startEpoch || actors().size() != 1 ||
            !fate.pEncounter->getBNpc( fate.startLayout ) )
          return false;
        pMgr->start( fate, now + 100 );
        if( fate.status != Common::FateStatus::Active || fate.started != now + 100 )
          return false;
      }
      auto spawned = actors();
      if( spawned.empty() || pMgr->eligible( fate, now ) )
        return false;
      for( auto& pNpc : spawned )
      {
        pPlayer->setPos( pNpc->getPos(), false );
        if( ( pNpc->getBNpcType() != Common::BNpcType::Friendly && !inRange( fate, *pPlayer ) ) ||
            pPlayer->canInteractWithFate( *pNpc ) )
          return false;
        pPlayer->setFateId( id );
        if( !pNpc->canInteractWithFate( *pPlayer ) )
          return false;
        pPlayer->setFateId( 0 );
      }
      if( fate.protectLayout )
      {
        auto pGuard = fate.pEncounter->getBNpc( fate.protectLayout );
        auto pBoss = fate.pEncounter->getBNpc( fate.bossLayout );
        if( !pGuard || !pBoss || !pBoss->hateListHasActor( pGuard ) )
          return false;
        pMgr->onDeath( *pGuard );
        if( !fate.failed || fate.progress )
          return false;
        pMgr->finish( fate, now + 1, false );
        pMgr->remove( fate );
        pMgr->activate( fate, now + 2 );
        pMgr->start( fate, now + 3 );
      }
      if( fate.collection )
      {
        if( fate.collection->objects.size() != fate.collection->positions.size() )
          return false;
        pMgr->finish( fate, now + 300000, false );
        pMgr->remove( fate );
        if( !fate.collection->objects.empty() || territory.getBNpcs().size() != baseline )
          return false;
        fate.nextStart = 0;
        continue;
      }
      if( id == 142 )
      {
        const uint32_t bases[] = { 488, 601, 602 };
        const uint32_t counts[] = { 1, 3, 9 };
        const uint32_t hp[] = { 1476, 738, 181 };
        for( uint32_t generation = 0; generation < 3; ++generation )
        {
          const auto wave = actors();
          if( wave.size() != counts[ generation ] )
            return false;
          for( const auto& pNpc : wave )
          {
            if( pNpc->getBNpcBaseId() != bases[ generation ] || pNpc->getMaxHp() != hp[ generation ] ||
                ( generation && pNpc->getLayoutId() != 3852622 ) )
              return false;
            pMgr->onDeath( *pNpc );
            territory.removeActor( pNpc );
            if( fate.progress != fate.completed * 100 / 13 )
              return false;
          }
        }
        if( !actors().empty() || fate.completed != 13 )
          return false;
        Logger::info( "Lou Carcolh split waves and 13-step progress passed" );
      }
      else if( !fate.bossLayout )
      {
        fate.pEncounter->update( now + 30000 );
        const auto cap = actors().size();
        fate.pEncounter->update( now + 60000 );
        if( actors().size() != cap || cap < 2 )
          return false;
        auto enemy = std::find_if( spawned.begin(), spawned.end(), []( const auto& pNpc ) {
          return pNpc->getBNpcType() == Common::BNpcType::Enemy;
        } );
        if( enemy == spawned.end() )
          return false;
        pMgr->onDeath( **enemy );
        territory.removeActor( *enemy );
        fate.pEncounter->update( now + 90000 );
        if( !fate.progress || actors().size() != cap )
          return false;
      }

      for( uint32_t wave = 0; wave < fate.goal && fate.completed < fate.goal; ++wave )
      {
        for( auto& pNpc : actors() )
        {
          if( pNpc->getBNpcType() == Common::BNpcType::Friendly )
            continue;
          pMgr->onDeath( *pNpc );
          if( !fate.bossLayout )
            territory.removeActor( pNpc );
        }
        fate.pEncounter->update( now + 120000 + wave * 30000 );
      }
      if( fate.progress != 100 || fate.completed != fate.goal || fate.failed )
        return false;
      pMgr->finish( fate, now + 300000, true );
      pMgr->remove( fate );
      if( pMgr->eligible( fate, now + 300001 ) || pMgr->eligible( fate, fate.nextStart ) != fate.enabled ||
          territory.getBNpcs().size() != baseline )
        return false;
      fate.nextStart = 0;
    }
    Logger::info( "Central Shroud FATE timeline smoke tests passed" );

    // Simulate the client handshake and one kill without writing currency to a character database.
    auto& boss = pMgr->m_fates.at( 123 );
    const auto gil = boss.gil;
    const auto seals = boss.seals;
    boss.gil = 0;
    boss.seals = 0;
    pPlayer->setTerritoryTypeId( territory.getTerritoryTypeId() );
    pPlayer->initInventory();
    pPlayer->setClassJob( Common::ClassJob::Gladiator );
    pPlayer->setLevel( 20 );
    pPlayer->setLookAt( Common::CharaLook::Tribe, 1 );
    pPlayer->setCurrentExp( 0 );
    pPlayer->setLoadingComplete( true );
    pPlayer->setPos( boss.definition.position, false );
    territory.pushActor( pPlayer );
    pMgr->m_nextRoll = now + 600000;
    pMgr->activate( boss, now );
    pMgr->update( now );
    pMgr->handleCommand( *pPlayer, PacketCommand::FATE_LEVEL_SYNC, 123, 1 );
    if( pPlayer->getFateId() || pPlayer->getLevelSync() )
      return false;
    pMgr->handleCommand( *pPlayer, PacketCommand::FATE_INIT_RETURN, 123, 0 );
    pMgr->handleCommand( *pPlayer, PacketCommand::FATE_LEVEL_SYNC, 123, 1 );
    if( pPlayer->getFateId() != 123 || pPlayer->getEffectiveLevel() != boss.syncLevel )
      return false;
    pMgr->handleCommand( *pPlayer, PacketCommand::FATE_LEVEL_SYNC, 123, 0 );
    if( pPlayer->getFateId() || pPlayer->getLevelSync() )
      return false;
    pMgr->handleCommand( *pPlayer, PacketCommand::FATE_LEVEL_SYNC, 123, 1 );
    auto pBoss = boss.pEncounter->getBNpc( boss.bossLayout );
    pBoss->hateListAdd( pPlayer, 1 );
    pBoss->setHp( ( pBoss->getMaxHp() + 1 ) / 2 );
    pMgr->update( now + 500 );
    if( boss.progress != 50 )
      return false;
    pMgr->onDeath( *pBoss );
    pMgr->update( now + 1000 );
    pMgr->update( now + 1500 );
    if( pPlayer->getFateId() || pPlayer->getLevelSync() || pPlayer->getCurrentExp() != boss.exp )
      return false;
    pMgr->update( now + 7000 );
    boss.gil = gil;
    boss.seals = seals;
    if( boss.pEncounter || !boss.announced.empty() || !boss.credit.empty() )
      return false;
    Logger::info( "FATE registration, sync, boss progress and single EXP payout passed" );

    auto& training = pMgr->m_fates.at( 136 );
    pMgr->activate( training, now + 7100 );
    auto pRecruit = training.pEncounter->getBNpc( training.startLayout );
    pPlayer->setPos( pRecruit->getPos(), false );
    pPlayer->resetHp();
    pMgr->updatePlayer( training, *pPlayer );
    pMgr->handleCommand( *pPlayer, PacketCommand::FATE_INIT_RETURN, 136, 0 );
    pMgr->handleCommand( *pPlayer, PacketCommand::FATE_START, 136, 0 );
    if( training.status != Common::FateStatus::Preparing )
    {
      Logger::error( "Training Day started without a valid recruit ID" );
      return false;
    }
    pMgr->handleCommand( *pPlayer, PacketCommand::FATE_START, 136, pRecruit->getId() );
    if( training.status != Common::FateStatus::Active || !training.pEncounter->getBNpc( training.bossLayout ) )
    {
      Logger::error( "Training Day failed to start, state {}, initialized {}, player HP {}, recruit HP {}, distance {}",
                     static_cast< uint8_t >( training.status ), training.initialized.count( pPlayer->getId() ),
                     pPlayer->getHp(), pRecruit->getHp(), Common::Util::distance( pPlayer->getPos(), pRecruit->getPos() ) );
      return false;
    }
    pMgr->finish( training, now + 7200, false );
    pMgr->remove( training );
    training.nextStart = 0;
    Logger::info( "FATE recruit interaction and boss activation passed" );

    auto& eventMgr = Common::Service< EventMgr >::ref();
    for( uint16_t id : { 601, 603 } )
    {
      auto& fate = pMgr->m_fates.at( id );
      if( !fate.collection )
      {
        Logger::error( "Collection FATE {} smoke test failed at line {}", id, __LINE__ );
        return false;
      }
      auto& collection = *fate.collection;
      pMgr->activate( fate, now );
      auto pNpc = fate.pEncounter->getBNpc( fate.startLayout );
      pPlayer->setPos( pNpc->getPos(), false );
      pMgr->updatePlayer( fate, *pPlayer );
      pMgr->handleCommand( *pPlayer, PacketCommand::FATE_INIT_RETURN, id, 0 );
      auto talk = [ & ]( uint32_t actorId, uint16_t scene ) {
        eventMgr.eventStart( *pPlayer, actorId, Common::FATE_DIRECTOR_ID, Event::EventHandler::Talk, 0, 0 );
        pMgr->onTalk( *pPlayer, actorId );
        auto pEvent = pPlayer->getEvent( Common::FATE_DIRECTOR_ID );
        return pEvent && pEvent->hasPlayedScene() && pEvent->getScenePlayParams()->getParams( scene );
      };
      auto close = [ & ]( uint16_t scene ) {
        eventMgr.handleReturnEventScene( *pPlayer, Common::FATE_DIRECTOR_ID, scene, 0, 0, {} );
      };
      pMgr->interact( *pPlayer );
      auto pIntro = pPlayer->getEvent( Common::FATE_DIRECTOR_ID );
      if( !pIntro || !pIntro->getScenePlayParams()->getParams( 3 ) )
      {
        Logger::error( "Collection FATE {} smoke test failed at line {}", id, __LINE__ );
        return false;
      }
      pMgr->handleCommand( *pPlayer, PacketCommand::FATE_START, id, pNpc->getId() );
      close( 3 );
      if( collection.objects.size() != ( id == 601 ? 6 : 8 ) || !talk( pNpc->getId(), 1 ) )
      {
        Logger::error( "Collection FATE {} smoke test failed at line {}", id, __LINE__ );
        return false;
      }
      close( 1 );

      const auto pNode = collection.objects.begin()->second;
      pPlayer->setPos( pNode->getPos(), false );
      if( !talk( pNode->getId(), 4 ) )
      {
        Logger::error( "Collection FATE {} smoke test failed at line {}", id, __LINE__ );
        return false;
      }
      close( 4 );
      pMgr->collect( *pPlayer, pNode->getId() );
      auto& inventory = collection.inventory[ pPlayer->getId() ];
      if( inventory.count != 1 || fate.progress )
      {
        Logger::error( "Collection FATE {} smoke test failed at line {}", id, __LINE__ );
        return false;
      }
      for( const auto& [ entityId, pEnemy ] : territory.getBNpcs() )
      {
        if( pEnemy->getFateId() == id && pEnemy->getBNpcType() == Common::BNpcType::Enemy )
        {
          pEnemy->hateListAdd( pPlayer, 1 );
          pMgr->onDeath( *pEnemy );
          break;
        }
      }
      if( inventory.count != 2 || fate.progress || !fate.credit.empty() )
      {
        Logger::error( "Collection FATE {} smoke test failed at line {}", id, __LINE__ );
        return false;
      }

      pPlayer->setPos( pNpc->getPos(), false );
      if( !talk( pNpc->getId(), 2 ) )
        return false;
      pPlayer->setPos( pNode->getPos(), false );
      eventMgr.handleYieldEventScene( *pPlayer, Common::FATE_DIRECTOR_ID, 2, 0, 2, { collection.item, 1 } );
      close( 2 );
      if( inventory.count != 2 || fate.progress )
        return false;
      pPlayer->setPos( pNpc->getPos(), false );
      auto handIn = [ & ]( uint32_t item, uint32_t quantity ) {
        if( !talk( pNpc->getId(), 2 ) )
          return false;
        eventMgr.handleYieldEventScene( *pPlayer, Common::FATE_DIRECTOR_ID, 2, 0, 2, { item, quantity } );
        eventMgr.handleYieldEventScene( *pPlayer, Common::FATE_DIRECTOR_ID, 2, 0, 2, { item, quantity } );
        close( 2 );
        return true;
      };
      if( !handIn( collection.item + 1, 1 ) || !handIn( collection.item, 3 ) || !handIn( collection.item, 1 ) ||
          inventory.count != 1 || fate.completed != 1 || fate.progress != 100 / fate.goal )
      {
        Logger::error( "Collection FATE {} smoke test failed at line {}", id, __LINE__ );
        return false;
      }

      for( uint32_t i = 0; i < fate.goal; ++i )
      {
        const auto pObject = std::next( collection.objects.begin(), ( i + 1 ) % collection.objects.size() )->second;
        pPlayer->setPos( pObject->getPos(), false );
        pMgr->collect( *pPlayer, pObject->getId() );
      }
      pPlayer->setPos( pNpc->getPos(), false );
      if( !handIn( collection.item, fate.goal - 1 ) || fate.progress != 100 || !collection.deadline || inventory.count != 2 ||
          !handIn( collection.item, 1 ) || inventory.count != 1 || fate.credit.at( pPlayer->getId() ) != fate.goal + 1 )
      {
        Logger::error( "Collection FATE {} smoke test failed at line {}", id, __LINE__ );
        return false;
      }

      const auto deadline = collection.deadline;
      const auto oldExp = pPlayer->getCurrentExp();
      const auto oldGil = fate.gil;
      const auto oldSeals = fate.seals;
      fate.gil = 0;
      fate.seals = 0;
      pMgr->m_nextUpdate = 0;
      pMgr->update( deadline - 500 );
      if( fate.finished || pPlayer->getCurrentExp() != oldExp )
      {
        Logger::error( "Collection FATE {} smoke test failed at line {}", id, __LINE__ );
        return false;
      }
      pMgr->update( deadline );
      pMgr->update( deadline + 500 );
      if( !fate.finished || pPlayer->getCurrentExp() != oldExp + fate.exp || !collection.inventory.empty() ||
          !collection.objects.empty() || territory.getEObj( pNode->getId() ) )
      {
        Logger::error( "Collection FATE {} smoke test failed at line {}", id, __LINE__ );
        return false;
      }
      pMgr->remove( fate );
      fate.gil = oldGil;
      fate.seals = oldSeals;
      fate.nextStart = 0;
      pMgr->m_nextUpdate = 0;
      Logger::info( "FATE {} collection, NPC hand-ins, grace period, payout and cleanup passed", id );
    }

    // A Mother Scorned reuses two layouts across eight distinct kills.
    auto& hogs = pMgr->m_fates.at( 127 );
    pPlayer->setLevel( hogs.definition.fateLevel );
    pPlayer->setPos( hogs.definition.position, false );
    pMgr->activate( hogs, now );
    pMgr->updatePlayer( hogs, *pPlayer );
    pMgr->handleCommand( *pPlayer, PacketCommand::FATE_INIT_RETURN, 127, 0 );
    if( pPlayer->getFateId() != 127 )
      return false;

    uint32_t kills = 0;
    for( uint8_t expected : { 12, 25, 37, 50, 62, 75, 87, 100 } )
    {
      hogs.pEncounter->update( now + kills * 12000 );
      const auto& enemies = territory.getBNpcs();
      auto it = std::find_if( enemies.begin(), enemies.end(), []( const auto& pair ) {
        return pair.second->getFateId() == 127 && pair.second->getBNpcNameId() == 542;
      } );
      if( it == enemies.end() )
        return false;
      auto pHog = it->second;
      pHog->hateListAdd( pPlayer, 1 );
      pMgr->onDeath( *pHog );
      pHog->hateListClear();
      territory.removeActor( pHog );
      ++kills;
      if( kills == 4 )
        pMgr->handleCommand( *pPlayer, PacketCommand::FATE_SYNC_CONTEXT_WORK, 127, 0 );
      auto pProgress = makeFateProgressPacket( pPlayer->getId(), hogs.definition.fateId, hogs.progress );
      if( pProgress->data().fateId != 127 || pProgress->data().progress != expected ||
          hogs.completed != kills || hogs.credit[ pPlayer->getId() ] != kills )
      {
        Logger::error( "A Mother Scorned kill {} expected {}%, got {}% with {} credit", kills, expected,
                       pProgress->data().progress, hogs.credit[ pPlayer->getId() ] );
        return false;
      }
    }
    const auto hogGil = hogs.gil;
    const auto hogSeals = hogs.seals;
    hogs.gil = 0;
    hogs.seals = 0;
    pPlayer->setCurrentExp( 0 );
    pMgr->update( now + 96000 );
    if( hogs.status != Common::FateStatus::Completed || pPlayer->getCurrentExp() != hogs.exp || pPlayer->getFateId() )
      return false;
    hogs.gil = hogGil;
    hogs.seals = hogSeals;
    pMgr->remove( hogs );
    hogs.nextStart = 0;
    pMgr->m_nextUpdate = 0;
    Logger::info( "A Mother Scorned progress packets, context resync and completion passed" );

    // Advance the actual scheduler through a full rotation, timeout and last-player exit.
    pMgr->m_nextRoll = 0;
    for( uint32_t step = 0; step < 4; ++step )
      pMgr->update( now + 10000 + step * 20000 );
    std::vector< Fate* > active;
    for( auto& [ id, fate ] : pMgr->m_fates )
    {
      if( !fate.pEncounter )
        continue;
      const auto& center = fate.definition.position;
      for( const auto* pOther : active )
      {
        const auto& other = pOther->definition.position;
        if( std::hypot( center.x - other.x, center.z - other.z ) <= fate.definition.position2.x + pOther->definition.position2.x )
          return false;
      }
      active.push_back( &fate );
    }
    if( active.size() != 4 )
      return false;
    auto& first = *active.front();
    pPlayer->setLevel( 1 );
    pPlayer->setPos( first.definition.position, false );
    pMgr->handleCommand( *pPlayer, PacketCommand::FATE_SYNC_CONTEXT_WORK, first.definition.fateId, 0 );
    if( pPlayer->getFateId() != first.definition.fateId )
      return false;
    pPlayer->setPos( first.definition.position.x, first.definition.position.y + first.definition.position2.y + 1.f,
                     first.definition.position.z, false );
    pMgr->update( now + 80000 );
    if( pPlayer->getFateId() )
      return false;
    pMgr->m_nextRoll = now + 1100000;
    pMgr->update( now + 1000000 );
    for( const auto* pFate : active )
      if( !pFate->finished || pFate->status != Common::FateStatus::Inactive || pFate->pEncounter ||
          !pFate->announced.empty() || !pFate->initialized.empty() )
        return false;
    if( territory.getBNpcs().size() != baseline )
      return false;

    // Enter an active Clever Girls, clear the opening wave and wait for the next schedule.
    auto& clever = pMgr->m_fates.at( 120 );
    const auto start = now + 1400000;
    pMgr->m_nextRoll = start + 100000;
    pMgr->activate( clever, start );
    pPlayer->setPos( clever.definition.position, false );
    territory.updateActorPosition( *pPlayer );
    pMgr->handleCommand( *pPlayer, PacketCommand::FATE_INIT_RETURN, 120, 0 );
    auto anoles = [ & ] {
      std::vector< Entity::BNpcPtr > result;
      for( const auto& pActor : pPlayer->getInRangeActors() )
      {
        auto pNpc = pActor->getAsBNpc();
        if( !pNpc || pNpc->getFateId() != 120 || pNpc->getBNpcNameId() != 120 || !pNpc->isAlive() )
          continue;
        NpcSpawnPacket spawn( *pNpc, *pPlayer );
        if( spawn.data().FATE == 120 && spawn.data().LayoutId == 3824728 && !spawn.data().PermissionInvisibility &&
            !( spawn.data().Flag & 8 ) && pPlayer->isActorSpawnIdValid( spawn.data().Index ) && pPlayer->canInteractWithFate( *pNpc ) )
          result.push_back( pNpc );
      }
      return result;
    };
    const auto opening = anoles();
    if( opening.size() != 3 )
    {
      Logger::error( "Clever Girls expected three visible Anoles, found {}", opening.size() );
      return false;
    }
    for( const auto& pNpc : opening )
    {
      pMgr->onDeath( *pNpc );
      territory.removeActor( pNpc );
    }
    for( uint32_t elapsed = 250; elapsed <= 12500; elapsed += 250 )
      pMgr->update( start + elapsed );
    if( clever.progress != 25 || anoles().size() != 3 )
      return false;

    // A transfer can happen with both an active context and a pending initialization.
    pMgr->activate( hogs, start + 13000 );
    if( !hogs.announced.count( pPlayer->getId() ) || pPlayer->getFateId() != 120 )
      return false;
    pMgr->clearPlayer( *pPlayer );
    if( pPlayer->getFateId() || !clever.announced.empty() || !clever.initialized.empty() ||
        !hogs.announced.empty() || !pMgr->m_directorPlayers.empty() )
      return false;
    territory.removeActor( pPlayer );
    if( territory.getBNpcs().size() != baseline )
      return false;
    pPlayer->setLevel( 20 );
    territory.pushActor( pPlayer );
    pMgr->activate( clever, start + 14000 );
    pMgr->handleCommand( *pPlayer, PacketCommand::FATE_INIT_RETURN, 120, 0 );
    pMgr->handleCommand( *pPlayer, PacketCommand::FATE_LEVEL_SYNC, 120, 1 );
    if( clever.progress || pPlayer->getFateId() != 120 || anoles().size() != 3 )
      return false;

    const auto expires = clever.started + clever.duration * 1000ULL;
    pMgr->m_nextRoll = expires + 10000;
    pMgr->update( expires - 250 );
    if( pPlayer->getLevelSync() != clever.syncLevel || !clever.pEncounter )
      return false;
    pMgr->update( expires );
    pMgr->handleCommand( *pPlayer, PacketCommand::FATE_SYNC_CONTEXT_WORK, 120, 0 );
    if( pPlayer->getLevelSync() || pPlayer->getFateId() || clever.pEncounter || !clever.announced.empty() ||
        !clever.initialized.empty() || !clever.synced.empty() || territory.getBNpcs().size() != baseline )
      return false;
    territory.removeActor( pPlayer );
    Logger::info( "Clever Girls spawns, reinforcements, transfer, re-entry and synced timeout passed" );
    for( auto& [ id, fate ] : pMgr->m_fates )
    {
      if( fate.pEncounter || !fate.announced.empty() || !fate.initialized.empty() )
        return false;
      fate.nextStart = 0;
    }
    pMgr->m_nextUpdate = 0;
    if( territory.getBNpcs().size() != baseline )
      return false;
    Logger::info( "FATE rotation, range exit, timeout and zone cleanup passed" );
    return true;
  }
}// namespace Sapphire::World::Manager
