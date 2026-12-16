#include "FateMgr.h"

#include <algorithm>
#include <cmath>
#include <filesystem>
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
#include <Network/PacketWrappers/FateContextWorkPacket.h>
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
        Fate fate{};
        fate.definition = Encounter::EncounterDefinition::load( folder + file.path().stem().string() );
        const auto id = fate.config().id;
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
    if( !fate.config().enabled || fate.pEncounter || time < fate.nextStart )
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
    if( fate.config().start == Encounter::FateStart::Immediate )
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
    Logger::info( "FATE {} ({}) started for {} seconds", fate.config().id, fate.definition.name, fate.config().duration );
    if( fate.config().collection )
    {
      const auto& config = *fate.config().collection;
      for( const auto& [ layout, pos ] : config.positions )
      {
        auto pObject = Entity::make_EventObject( m_territory.getNextEObjId(), config.object, 0, layout, 0, pos, 0.f, "", 0 );
        pObject->setFateId( fate.config().id );
        pObject->setScale( 1.f );
        fate.collection.objects.emplace( pObject->getId(), pObject );
        m_territory.addEObj( pObject );
      }
    }
    for( const auto& [ id, pPlayer ] : m_territory.getPlayers() )
      if( fate.initialized.count( id ) )
        sendContext( fate, *pPlayer );
  }

  static void sendFateProgress( Entity::Player& player, uint16_t fateId, uint8_t progress )
  {
    // Control 155 updates the cached percentage. The 3.3 client refreshes
    // the active duty objective when it receives the context work packet.
    sendActorControlSelf( player, player.getId(), SetFateProgress, fateId, progress );
    auto pPacket = std::make_shared< FateContextWorkPacket >( player.getId(), fateId, progress );
    server().queueForPlayer( player.getCharacterId(), pPacket );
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

      const auto deadline = fate.collection.deadline;
      const bool expired = deadline ? time >= deadline : time >= fate.started + fate.config().duration * 1000ULL;
      if( fate.failed || ( !fate.config().collection && fate.completed >= fate.config().goal ) || expired )
      {
        const bool success = !fate.failed && fate.completed >= fate.config().goal;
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
          if( fate.config().start == Encounter::FateStart::Proximity && fate.initialized.count( playerId ) &&
              pPlayer->isAlive() && inRange( fate, *pPlayer ) )
          {
            start( fate, time );
            break;
          }
        }
        continue;
      }

      if( !deadline )
        fate.pEncounter->update( time );
      if( fate.config().trackHpLayout )
      {
        if( auto pBoss = fate.pEncounter->getBNpc( fate.config().trackHpLayout ); pBoss && pBoss->isAlive() )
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
            return fate.config().level <= level + 5 && level <= fate.config().syncLevel;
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
      fate.nextStart = time + fate.config().cooldown * 1000ULL;
      Logger::error( "Cannot start FATE {}: {}", fate.definition.key, e.what() );
      return;
    }
  }

  void FateMgr::sendContext( const Fate& fate, Entity::Player& player ) const
  {
    const auto id = fate.config().id;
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
    pTime->data().duration = fate.startEpoch ? fate.config().duration : 0;
    if( fate.config().collection && fate.collection.deadline )
      pTime->data().duration = fate.config().collection->graceSeconds;
    server().queueForPlayer( player.getCharacterId(), pTime );

    sendActorControlSelf( player, player.getId(), SetFateState, id, static_cast< uint8_t >( fate.status ) );
    sendFateProgress( player, id, fate.progress );
    if( fate.config().collection )
    {
      sendInventory( fate, player );
      if( auto pNpc = fate.pEncounter->getBNpc( fate.config().startLayout ) )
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
      if( it != m_fates.end() && it->second.config().collection && it->second.initialized.count( player.getId() ) &&
          !it->second.finished && pNpc->getLayoutId() == it->second.config().startLayout )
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
      auto pNpc = fate.pEncounter->getBNpc( fate.config().startLayout );
      if( pNpc && pNpc->getId() == value && pNpc->isAlive() && Common::Util::distance( player.getPos(), pNpc->getPos() ) <= 6.f )
        start( fate, Common::Util::getTimeMs() );
    }
    else if( command == PacketCommand::FATE_LEVEL_SYNC && fate.initialized.count( player.getId() ) )
    {
      if( value == 1 && inRange( fate, player ) && player.getLevel() > fate.config().syncLevel && !player.getLevelSync() && !player.getFateId() )
        setParticipation( player, it->first, fate.config().syncLevel );
      else if( !value && player.getFateId() == id && fate.synced.count( player.getId() ) )
        setParticipation( player, 0, 0 );
    }
  }

  void FateMgr::updatePlayer( Fate& fate, Entity::Player& player )
  {
    if( !player.isLoadingComplete() || OfflineParty::isCompanion( player.getId() ) )
      return;
    const auto id = fate.config().id;
    if( m_directorPlayers.insert( player.getId() ).second )
      sendActorControlSelf( player, player.getId(), DirectorInit, Common::FATE_DIRECTOR_ID, UINT16_MAX );
    if( fate.announced.insert( player.getId() ).second )
      sendActorControlSelf( player, player.getId(), CreateFate, id );
    if( !fate.initialized.count( player.getId() ) )
      return;

    if( player.getFateId() == id )
    {
      if( !inRange( fate, player ) || player.getEffectiveLevel() > fate.config().syncLevel )
        setParticipation( player, 0, 0 );
    }
    else if( !player.getFateId() && player.getLevel() <= fate.config().syncLevel && inRange( fate, player ) )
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
      changeSync = fate.synced.erase( player.getId() ) && player.getLevelSync() == fate.config().syncLevel;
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
    const auto& inventory = fate.collection.inventory;
    auto it = inventory.find( player.getId() );
    auto pPacket = makeZonePacket< FFXIVIpcFatePcWork >( player.getId() );
    pPacket->data().fateId = fate.config().id;
    pPacket->data().itemCount = it == inventory.end() ? 0 : it->second.count;
    server().queueForPlayer( player.getCharacterId(), pPacket );
  }

  bool FateMgr::receiveItem( Fate& fate, Entity::Player& player, uint32_t amount )
  {
    auto& inventory = fate.collection.inventory[ player.getId() ];
    if( inventory.count >= 99 || !player.isAlive() || fate.collection.deadline )
      return false;

    amount = std::min( amount, 99u - inventory.count );
    inventory.count += static_cast< uint8_t >( amount );
    sendInventory( fate, player );
    sendActorControlSelf( player, player.getId(), ObtainFateItem, fate.config().collection->item, amount );
    return true;
  }

  void FateMgr::collect( Entity::Player& player, uint32_t actorId )
  {
    auto it = m_fates.find( player.getFateId() );
    if( it == m_fates.end() )
      return;
    auto& fate = it->second;
    if( !fate.config().collection || fate.status != Common::FateStatus::Active || !fate.initialized.count( player.getId() ) ||
        !inRange( fate, player ) || Common::Util::getTimeMs() >= fate.started + fate.config().duration * 1000ULL )
      return;

    auto& collection = fate.collection;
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
    pPacket->data().fateId = fate.config().id;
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
      if( !fate.config().collection || !fate.pEncounter || fate.finished || !fate.initialized.count( player.getId() ) || !inRange( fate, player ) )
        continue;

      auto pNpc = fate.pEncounter->getBNpc( fate.config().startLayout );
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
    if( !fate.pEncounter || !fate.config().collection || fate.finished || !fate.initialized.count( player.getId() ) ||
        !inRange( fate, player ) )
      return;

    auto& eventMgr = Common::Service< EventMgr >::ref();
    const auto id = fate.config().id;
    const auto& config = *fate.config().collection;
    auto& collection = fate.collection;
    auto pNpc = fate.pEncounter->getBNpc( fate.config().startLayout );
    if( pNpc && pNpc->getId() == actorId && pNpc->isAlive() && Common::Util::distance( player.getPos(), pNpc->getPos() ) <= 6.f )
    {
      if( fate.status == Common::FateStatus::Preparing )
      {
        eventMgr.playScene( player, Common::FATE_DIRECTOR_ID, 3, HIDE_HOTBAR, { id, config.intro } );
        return;
      }

      const bool hasItems = collection.inventory[ player.getId() ].count != 0;
      const auto request = collection.deadline ? config.extra : config.request;
      const auto empty = collection.deadline ? config.complete : config.empty;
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
      if( fate.config().collection && fate.status == Common::FateStatus::Active && fate.initialized.count( player.getId() ) &&
          player.isAlive() && inRange( fate, player ) && results[ 0 ] == fate.config().collection->item &&
          results[ 1 ] <= fate.collection.inventory[ player.getId() ].count &&
          now < ( fate.collection.deadline ? fate.collection.deadline : fate.started + fate.config().duration * 1000ULL ) )
      {
        auto pNpc = fate.pEncounter->getBNpc( fate.config().startLayout );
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
    auto& collection = fate.collection;
    collection.inventory[ player.getId() ].count -= static_cast< uint8_t >( quantity );
    sendInventory( fate, player );
    fate.credit[ player.getId() ] += quantity;
    if( collection.deadline )
      return;

    fate.completed += std::min( quantity, fate.config().goal - fate.completed );
    fate.progress = static_cast< uint8_t >( 100ULL * fate.completed / fate.config().goal );
    if( fate.completed == fate.config().goal )
    {
      collection.deadline = Common::Util::getTimeMs() + fate.config().collection->graceSeconds * 1000ULL;
      fate.startEpoch = Common::Util::getTimeSeconds();
    }
    for( const auto& [ id, pPlayer ] : m_territory.getPlayers() )
    {
      if( !fate.initialized.count( id ) )
        continue;
      if( collection.deadline )
        sendContext( fate, *pPlayer );
      else
        sendFateProgress( *pPlayer, fate.config().id, fate.progress );
    }
  }

  void FateMgr::clearCollection( Fate& fate )
  {
    if( !fate.config().collection )
      return;
    auto& collection = fate.collection;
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
    if( !fate.pEncounter || fate.finished || fate.failed || fate.completed >= fate.config().goal )
      return;

    using Outcome = Encounter::FateDefeat::Type;
    const auto effect = fate.pEncounter->onParticipantDefeated( npc );
    if( effect.type == Outcome::Fail )
    {
      fate.failed = true;
      return;
    }
    if( fate.status != Common::FateStatus::Active || effect.type == Outcome::None )
      return;

    if( effect.type == Outcome::Advance )
    {
      fate.completed += std::min( effect.amount, fate.config().goal - fate.completed );
      fate.progress = static_cast< uint8_t >( 100ULL * fate.completed / fate.config().goal );
    }
    const auto targets = npc.getHateList();
    for( const auto& [ id, pPlayer ] : m_territory.getPlayers() )
    {
      if( !fate.initialized.count( id ) )
        continue;
      if( effect.type == Outcome::Advance )
        sendFateProgress( *pPlayer, it->first, fate.progress );
      if( pPlayer->getFateId() != it->first || !inRange( fate, *pPlayer ) )
        continue;
      for( const auto& pTarget : targets )
      {
        auto pMember = pTarget->getAsPlayer();
        if( pMember && pMember->getFateId() == it->first &&
            ( pMember == pPlayer || ( pPlayer->getPartyId() && pMember->getPartyId() == pPlayer->getPartyId() ) ) )
        {
          if( effect.type == Outcome::GrantItem )
            receiveItem( fate, *pPlayer, effect.amount );
          else
            fate.credit[ id ] += effect.amount;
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
    const uint8_t rank = credit * 2ULL >= fate.config().goal ? 0 : credit * 4ULL >= fate.config().goal ? 1
                                                                                     : 2;
    const auto scale = [ rank ]( uint32_t amount ) {
      const auto percent = rank == 0 ? 100u : rank == 1 ? 60u
                                                        : 30u;
      return static_cast< uint32_t >( static_cast< uint64_t >( amount ) * percent / 100 );
    };
    auto pPacket = makeZonePacket< FFXIVIpcFateReward >( player.getId() );
    auto& result = pPacket->data();
    result = {};
    result.fateId = fate.config().id;
    result.flags = 1;
    result.rank = rank;
    const auto exp = scale( fate.config().exp );
    result.exp = playerMgr().onGainExp( player, exp );
    OfflineParty::creditFate( player, exp );
    auto award = [ & ]( Common::CurrencyType type, uint32_t amount ) -> uint32_t {
      if( !amount )
        return 0;
      const auto before = player.getCurrency( type );
      player.addCurrency( type, amount );
      return player.getCurrency( type ) - before;
    };
    result.gil = award( Common::CurrencyType::Gil, scale( fate.config().gil ) );
    const auto gc = player.getGc();
    if( gc >= 1 && gc <= 3 )
    {
      static const Common::CurrencyType seals[] = { Common::CurrencyType::StormSeal, Common::CurrencyType::SerpentSeal, Common::CurrencyType::FlameSeal };
      result.seals = award( seals[ gc - 1 ], scale( fate.config().seals ) );
    }
    server().queueForPlayer( player.getCharacterId(), pPacket );
  }

  void FateMgr::finish( Fate& fate, uint64_t time, bool success )
  {
    if( fate.finished )
      return;
    fate.finished = time;
    fate.nextStart = time + fate.config().cooldown * 1000ULL;
    fate.status = success ? Common::FateStatus::Completed : Common::FateStatus::Inactive;
    clearCollection( fate );
    for( const auto& [ id, pPlayer ] : m_territory.getPlayers() )
    {
      if( fate.initialized.count( id ) )
      {
        if( fate.config().collection )
        {
          sendInventory( fate, *pPlayer );
          if( auto pNpc = fate.pEncounter->getBNpc( fate.config().startLayout ) )
            sendActorControlSelf( *pPlayer, id, UnregisterFateActor, pNpc->getId() );
        }
        sendActorControlSelf( *pPlayer, id, SetFateState, fate.config().id, static_cast< uint8_t >( fate.status ) );
      }
      if( pPlayer->getFateId() != fate.config().id )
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
      sendActorControlSelf( player, player.getId(), RemoveFate, fate.config().id );
    fate.initialized.erase( player.getId() );
  }

  void FateMgr::remove( Fate& fate )
  {
    for( const auto& [ id, pPlayer ] : m_territory.getPlayers() )
      removeContext( fate, *pPlayer );
    clearCollection( fate );
    Logger::info( "FATE {} ({}) removed at {}%", fate.config().id, fate.definition.name, fate.progress );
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
      if( fate.config().collection )
        fate.collection.inventory.erase( player.getId() );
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
}// namespace Sapphire::World::Manager
