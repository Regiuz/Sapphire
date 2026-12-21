
#include <Common.h>
#include <Logging/Logger.h>
#include <Util/Util.h>
#include <Util/UtilMath.h>
#include <Exd/ExdData.h>
#include <Network/CommonActorControl.h>
#include <Service.h>
#include "Event/Director.h"
#include "Event/EventDefs.h"
#include "Script/ScriptMgr.h"
#include "WorldServer.h"
#include "Manager/PlayerMgr.h"
#include "Manager/TerritoryMgr.h"
#include "Manager/EventMgr.h"
#include "Manager/WarpMgr.h"
#include "Network/Util/PacketUtil.h"
#include "Actor/Player.h"
#include "Actor/EventObject.h"

#include "Network/PacketWrappers/ActorControlPacket.h"
#include "Network/PacketWrappers/ActorControlSelfPacket.h"

#include "Event/EventHandler.h"

#include "InstanceContent.h"
#include "Dungeon.h"
#include "xiv_offline/OfflineParty.h"
#include "xiv_offline/OfflineMode.h"
#include "Network/PacketWrappers/UpdateContentPacket.h"
#include "Action/Resurrection.h"
#include "InstanceObjectCache.h"

#include <Encounter/Encounter.h>
#include <Task/MoveTerritoryTask.h>

#include "DatCategories/InstanceObjectParser.h"


using namespace Sapphire::Common;
using namespace Sapphire::Network::Packets;
using namespace Sapphire::Network::Packets::WorldPackets::Server;
using namespace Sapphire::Network::ActorControl;
using namespace Sapphire::World::Manager;

Sapphire::InstanceContent::InstanceContent( std::shared_ptr< Excel::ExcelStruct< Excel::InstanceContent > > pInstanceConfiguration,
                                            std::shared_ptr< Excel::ExcelStruct< Excel::ContentFinderCondition > > pContentFinderCondition,
                                            uint16_t territoryType,
                                            uint32_t guId,
                                            const std::string& internalName,
                                            const std::string& contentName,
                                            uint32_t instanceContentId ) :
  Territory( static_cast< uint16_t >( territoryType ), guId, internalName, contentName ),
  Director( Event::Director::InstanceContent, instanceContentId ),
  m_instanceConfiguration( pInstanceConfiguration ),
  m_contentFinderCondition( pContentFinderCondition ),
  m_instanceContentId( instanceContentId ),
  m_state( InstanceContentState::Created ),
  m_pEntranceEObj( nullptr ),
  m_instanceCommenceTime( 0 ),
  m_voteState( false ),
  m_currentBgm( pInstanceConfiguration->data().Music ),
  m_instanceExpireTime( Util::getTimeSeconds() + 300 ),
  m_instanceTerminateTime( 0 ),
  m_instanceResetTime( 0 ),
  m_instanceResetFinishTime( 0 ),
  m_instanceTerminate( false )
{

}

bool Sapphire::InstanceContent::init()
{
  if( !Territory::init() )
    return false;

  auto& scriptMgr = Common::Service< Scripting::ScriptMgr >::ref();
  scriptMgr.onInstanceInit( *this );

  return true;
}


Sapphire::InstanceContent::~InstanceContent()
{

}

uint32_t Sapphire::InstanceContent::getInstanceContentId() const
{
  return m_instanceContentId;
}

std::shared_ptr< Excel::ExcelStruct< Excel::InstanceContent > > Sapphire::InstanceContent::getInstanceConfiguration() const
{
  return m_instanceConfiguration;
}

void Sapphire::InstanceContent::onPlayerZoneIn( Entity::Player& player )
{
  Logger::debug( "InstanceContent::onPlayerZoneIn: Territory#{0}|{1}, Entity#{2}",
                 getGuId(), getTerritoryTypeId(), player.getId() );

  if( isTerminationReady() ) // wtf
  {
    Logger::warn( "Entity#{0} Appear for a terminated instance!", player.getId() );
    playerMgr().onExitInstance( player );
    return;
  }

  player.setCondition( PlayerCondition::BoundByDuty );
  player.setDirectorInitialized( false );
  sendDirectorInit( player );
}

void Sapphire::InstanceContent::onLeaveTerritory( Entity::Player& player )
{
  Logger::debug( "InstanceContent::onLeaveTerritory: Territory#{0}|{1}, Entity#{2}",
                 getGuId(), getTerritoryTypeId(), player.getId() );

  // A wipe reloads the same territory. Keep the original reservation for that transfer.
  const bool resetting = m_state == InstanceContentState::DutyReset && player.getTerritoryId() == getGuId() &&
                         player.isConnected() && !m_exitingPlayers.count( player.getId() );
  if( !resetting )
  {
    unbindPlayer( player.getId() );
    if( player.isConnected() )
    {
      World::OfflineParty::endDuty( player );
      Common::Service< World::WorldServer >::ref().queueForPlayer( player.getCharacterId(),
                                                                   makeUpdateContent( player.getId(), getTerritoryTypeId(), 5 ) );
    }
  }

  clearDirector( player );
  if( !resetting )
    Common::Service< World::WorldServer >::ref().instanceEvents().playerRemoved.publish( { *this, player } );
}

void Sapphire::InstanceContent::updateState( uint64_t tickCount )
{
  switch( m_state )
  {
    case InstanceContentState::Created:
    {
      if( !getInstancePlayerCount() )
        return;

      if( m_spawnedPlayers.size() != m_boundPlayerIds.size() )
      {
        return;
      }

      for( auto playerId : m_boundPlayerIds )
      {
        auto it = m_playerMap.find( playerId );
        if( it == m_playerMap.end() )
          return;

        auto pPlayer = it->second;
        if( !pPlayer->isLoadingComplete() ||
            !pPlayer->isDirectorInitialized() ||
            pPlayer->isInCutscene() )
          return;
      }

      if( m_instanceCommenceTime == 0 )
      {
        m_instanceCommenceTime = tickCount + instanceStartDelay;
        return;
      }
      else if( tickCount < m_instanceCommenceTime )
        return;

      m_instanceExpireTime = Util::getTimeSeconds() + m_instanceConfiguration->data().Time * 60u;
      sendDutyCommence();

      if( m_pEntranceEObj )
        m_pEntranceEObj->setHidden( true );
      setState( InstanceContentState::DutyInProgress );

      break;
    }


    case InstanceContentState::DutyReset:
    {
      if( m_instanceResetTime == 0 )
      {
        sendDutyReset();
        m_instanceResetTime = tickCount + 3000;

        return;
      }
      else if( tickCount < m_instanceResetTime )
        return;

      if( m_instanceResetFinishTime == 0 )
      {
        m_instanceResetFinishTime = tickCount + 5000;

        for( auto& [ name, pEncounter ] : m_encounters )
        {
          if( pEncounter->getStatus() != World::Encounter::EncounterStatus::SUCCESS &&
              pEncounter->getStatus() != World::Encounter::EncounterStatus::UNINITIALIZED )
            pEncounter->reset();
        }

        if( m_pControllerEncounter )
          m_pControllerEncounter->reset();

        std::vector< Entity::PlayerPtr > playerList;

        auto& warpMgr = Common::Service< WarpMgr >::ref();
        auto& server = Common::Service< World::WorldServer >::ref();
        for( const auto& playerIt : m_playerMap )
        {
          auto pPlayer = playerIt.second;

          // Suspend companions until the return warp has completed.
          pPlayer->setCondition( Common::PlayerCondition::BetweenAreas );
          pPlayer->removeSingleStatusEffectById( World::Action::Resurrection::PendingRaise );
          pPlayer->resetHp();
          pPlayer->resetMp();
          pPlayer->setStatus( Common::ActorStatus::Idle );

          movePlayerToEntrance( *pPlayer );
          World::OfflineParty::resetDuty( *pPlayer );

          playerList.push_back( pPlayer );
        }

        for( const auto& pPlayer : playerList )
        {
          if( Common::isOfflineSession() )
          {
            // Return inside this duty. Re-entering the territory would clear
            // the director, replay coffer notifications and wait for a new init.
            Network::Util::Packet::sendHudParam( *pPlayer );
            warpMgr.requestWarp( *pPlayer, WarpType::WARP_TYPE_EXIT_RANGE, pPlayer->getPos(), pPlayer->getRot() );
          }
          else
            warpMgr.requestMoveTerritory( *pPlayer, WarpType::WARP_TYPE_INSTANCE_CONTENT, getGuId(), pPlayer->getPos(), pPlayer->getRot() );
        }

        if( m_pEntranceEObj )
          m_pEntranceEObj->setHidden( Common::isOfflineSession() );

        server.instanceEvents().reset.publish( { *this } );

        return;
      }
      else if( tickCount < m_instanceResetFinishTime )
        return;

      for( const auto& playerIt : m_playerMap )
      {
        auto pPlayer = playerIt.second;

        if( !pPlayer->isLoadingComplete() ||
            !pPlayer->isDirectorInitialized() ||
            pPlayer->isInCutscene() )
          return;
      }

      if( m_pEntranceEObj )
        m_pEntranceEObj->setHidden( true );
      sendForward();

      setState( InstanceContentState::DutyInProgress );

      m_instanceResetTime = 0;
      m_instanceResetFinishTime = 0;
      break;
    }

    case InstanceContentState::DutyInProgress:
    {
      // Offline companions cannot vote. The 3.3 client displays an abandon
      // vote result if it receives this update without an active ballot.
      if( !getVoteState() && m_instanceCommenceTime + 900000 < tickCount && !Common::isOfflineSession() )
        setVoteState( true );

      if( getExpireValue() == 0 )
      {
        terminate( TerminateReason::TimeExpired );
        return;
      }

      if( !getInstancePlayerCount() )
      {
        m_instanceTerminate = true;
        return;
      }

      // Companions have no session in m_playerMap. Allow time for a Raise cast
      // and leave the choice to the player while a resurrection offer is active.
      bool wiped = m_exitingPlayers.empty();
      for( auto id : m_boundPlayerIds )
      {
        auto it = m_playerMap.find( id );
        if( it == m_playerMap.end() || !it->second->isLoadingComplete() || it->second->isAlive() ||
            it->second->hasStatusEffect( World::Action::Resurrection::PendingRaise ) )
        {
          wiped = false;
          break;
        }
      }
      if( !wiped )
        m_wipeDeadline = 0;
      else if( !m_wipeDeadline )
        m_wipeDeadline = tickCount + 12000;
      else if( tickCount >= m_wipeDeadline )
      {
        m_wipeDeadline = 0;
        setState( InstanceContentState::DutyReset );
        return;
      }

      updateBNpcs( tickCount );

      break;
    }


    case InstanceContentState::DutyFinished:
    {
      if( !getInstancePlayerCount() )
        m_instanceTerminate = true;

      if( !m_completionSent )
      {
        sendDutyComplete();

        for( auto& [ name, pEncounter ] : m_encounters )
          if( pEncounter )
            pEncounter->removeBNpcs();

        if( m_pControllerEncounter )
          m_pControllerEncounter->removeBNpcs();

        return;
      }

      break;
    }

    case InstanceContentState::Terminate:
    {
      if( tickCount >= m_instanceTerminateTime + 3000 )
      {
        for( auto playerId : m_boundPlayerIds )
        {
          if( auto it = m_playerMap.find( playerId ); it != m_playerMap.end() )
            playerMgr().onExitInstance( *it->second );
        }
      }
      if( !getInstancePlayerCount() )
        m_instanceTerminate = true;
      return;
    }
  }
}


Sapphire::World::Dungeon& Sapphire::InstanceContent::getDungeon()
{
  if( !m_pDungeon )
    m_pDungeon = std::make_unique< World::Dungeon >( *this );
  return *m_pDungeon;
}

void Sapphire::InstanceContent::onUpdate( uint64_t tickCount )
{
  auto& scriptMgr = Common::Service< Scripting::ScriptMgr >::ref();

  updateSpawnPoints();
  updateState( tickCount );
  if( m_state != InstanceContentState::Terminate && m_state != InstanceContentState::DutyReset )
    scriptMgr.onInstanceUpdate( *this, tickCount );
  if( m_pDungeon && ( m_state == InstanceContentState::DutyInProgress || m_state == InstanceContentState::DutyFinished ) )
    m_pDungeon->update( tickCount );
  else if( m_pDungeon && m_state != InstanceContentState::Terminate )
    m_pDungeon->updateLoot( tickCount );

  // A scripted victory can enable the exit immediately. Apply credit before the next player request.
  if( m_state == InstanceContentState::DutyFinished && !m_completionSent )
    updateState( tickCount );

  m_lastUpdate = tickCount;
}

void Sapphire::InstanceContent::onEventHandlerOrder( Entity::Player& player, uint32_t arg0, uint32_t arg1,
                                                     uint32_t arg2, uint32_t arg3, uint32_t arg4 )
{
  if( arg0 == getDirectorId() )
  {
    switch( arg1 )
    {
      case EventHandlerOrderId::SheetDataReady:
      {
        break;
      }
      case EventHandlerOrderId::AbortContent:
      {
        switch( arg2 )
        {
          case 0: // Leave content
          case 1: // Force leave (AFK timer)
            playerMgr().onExitInstance( player );
            break;
        }
        break;
      }
      case 0x40000001: // 3.3 cutscene notification. Scene return advances the script.
      case EventHandlerOrderId::LuaOnStartCutscene:
      {
        Logger::debug( "[{}] Instance {:#x} cutscene order {:#x}, argument {}", player.getId(), arg0, arg1, arg2 );

        break;
      }
      case EventHandlerOrderId::VoteRequest:
      {
        Logger::debug( "[{0}] InstanceContent::onEventHandlerOrder: VoteRequest {1}.",
                       player.getId(), arg1 );
        break;
      }
      case EventHandlerOrderId::VoteReplay:
      {
        Logger::debug( "[{0}] InstanceContent::onEventHandlerOrder: VoteReplay {1} Accept {2}.",
                       player.getId(), arg1, arg2 );
        break;
      }
      default:
      {
        Logger::error( "[{0}] InstanceContent::onEventHandlerOrder: Unknown order {1:X}.",
                       player.getId(), arg1 );
        break;
      }
    }
  }
}

void Sapphire::InstanceContent::onInitDirector( Entity::Player& player )
{
  sendDirectorVars( player );
  player.setDirectorInitialized( true );
}

void Sapphire::InstanceContent::onDirectorSync( Entity::Player& player )
{
  auto& server = Common::Service< World::WorldServer >::ref();
  server.queueForPlayer( player.getCharacterId(), makeActorControlSelf( player.getId(), DirectorUpdate, 0x00110001, 0x80000000, 1 ) );
}

void Sapphire::InstanceContent::setVar( uint8_t index, uint8_t value )
{
  setDirectorVar( index, value );

  for( const auto& playerIt : m_playerMap )
  {
    if( playerIt.second->isDirectorInitialized() )
      sendDirectorVars( *playerIt.second );
  }

  Common::Service< World::WorldServer >::ref().instanceEvents().directorVarUpdated.publish( { *this, index, value } );
}

void Sapphire::InstanceContent::setSequence( uint8_t value )
{
  setDirectorSequence( value );

  for( const auto& playerIt : m_playerMap )
  {
    if( playerIt.second->isDirectorInitialized() )
      sendDirectorVars( *playerIt.second );
  }

  Common::Service< World::WorldServer >::ref().instanceEvents().directorSequenceUpdated.publish( { *this, value } );
}

void Sapphire::InstanceContent::setFlags( uint8_t value )
{
  setDirectorFlags( value );

  for( const auto& playerIt : m_playerMap )
  {
    if( playerIt.second->isDirectorInitialized() )
      sendDirectorVars( *playerIt.second );
  }

  Common::Service< World::WorldServer >::ref().instanceEvents().directorFlagsUpdated.publish( { *this, value } );
}

void Sapphire::InstanceContent::setCustomVar( uint32_t var, uint64_t value )
{
  Director::setCustomVar( var, value );

  Common::Service< World::WorldServer >::ref().instanceEvents().customVarUpdated.publish( { *this, var, value } );
}

void Sapphire::InstanceContent::startQte()
{
  auto& server = Common::Service< World::WorldServer >::ref();
  for( const auto& playerIt : m_playerMap )
  {
    auto player = playerIt.second;
    server.queueForPlayer( player->getCharacterId(), makeActorControlSelf( player->getId(), DirectorUpdate, getDirectorId(), 0x8000000A ) );
  }
}

void Sapphire::InstanceContent::startEventCutscene()
{
  auto& server = Common::Service< World::WorldServer >::ref();
  // TODO: lock player movement
  for( const auto& playerIt : m_playerMap )
  {
    auto player = playerIt.second;
    server.queueForPlayer( player->getCharacterId(), makeActorControlSelf( player->getId(), DirectorUpdate, getDirectorId(), 0x80000008 ) );
  }
}

void Sapphire::InstanceContent::endEventCutscene()
{
  auto& server = Common::Service< World::WorldServer >::ref();
  for( const auto& playerIt : m_playerMap )
  {
    auto player = playerIt.second;
    server.queueForPlayer( player->getCharacterId(), makeActorControlSelf( player->getId(), DirectorUpdate, getDirectorId(), 0x80000009 ) );
  }
}

void Sapphire::InstanceContent::onAddEObj( Entity::EventObjectPtr object )
{
  if( object->getName() != "none" )
    m_eventObjectMap[ object->getName() ] = object;
  if( object->getName() == "Entrance" )// start
    m_pEntranceEObj = object;

  auto& exdData = Common::Service< Data::ExdData >::ref();
  auto objData = exdData.getRow< Excel::EObj >( object->getBaseId() );
  if( objData )
  {
    m_eventIdToObjectMap[ objData->data().EventHandler ] = object;
  }
  else
    Logger::error( "InstanceContent::onAddEObj Territory " +
                   m_internalName + ": No EObj data found for EObj with ID: " +
                   std::to_string( object->getBaseId() ) );
}

void Sapphire::InstanceContent::sendSharedGroup( uint32_t sharedGroupId, uint32_t timeIndex )
{
  auto& server = Common::Service< World::WorldServer >::ref();
  for( const auto& playerIt : m_playerMap )
  {
    auto player = playerIt.second;
    server.queueForPlayer( player->getCharacterId(), makeActorControlSelf( player->getId(), DirectorUpdate, getDirectorId(),
                                                                              DirectorEventId::SetSharedGroupId, sharedGroupId, timeIndex ) );
  }
}

void Sapphire::InstanceContent::sendInvalidateTodoList()
{
  auto& server = Common::Service< World::WorldServer >::ref();
  for( const auto& playerIt : m_playerMap )
  {
    auto player = playerIt.second;
    server.queueForPlayer( player->getCharacterId(), makeActorControlSelf( player->getId(), DirectorUpdate, getDirectorId(),
                                                                              DirectorEventId::InvalidateTodoList ) );
  }
}

void Sapphire::InstanceContent::sendDutyComplete()
{
  if( m_completionSent || m_state != InstanceContentState::DutyFinished )
    return;

  m_completionSent = true;
  auto& server = Common::Service< World::WorldServer >::ref();
  for( const auto& playerIt : m_playerMap )
  {
    auto player = playerIt.second;
    if( !isPlayerBound( player->getId() ) || m_exitingPlayers.count( player->getId() ) )
      continue;

    server.queueForPlayer( player->getCharacterId(), makeActorControlSelf( player->getId(), DirectorUpdate, getDirectorId(),
                                                                           DirectorEventId::DutyComplete, m_instanceConfiguration->data().ClearMusic, 0 ) );
    if( player->getDutyProgress().complete( *player, m_instanceContentId ) )
    {
      // TotalExp and TotalGil include the rest of the instance. Only pay the first-clear bonus here.
      const auto& reward = m_instanceConfiguration->data().Reward;
      if( reward.BeginnerBonusExp )
      {
        playerMgr().onGainExp( *player, reward.BeginnerBonusExp );
      }
      if( reward.BeginnerBonusGil )
        player->addCurrency( Common::CurrencyType::Gil, reward.BeginnerBonusGil );
    }
  }
}

void Sapphire::InstanceContent::sendDutyCommence()
{
  auto& server = Common::Service< World::WorldServer >::ref();
  for( const auto& playerIt : m_playerMap )
  {
    auto player = playerIt.second;
    server.queueForPlayer( player->getCharacterId(), makeActorControlSelf( player->getId(), DirectorUpdate, getDirectorId(),
                                                                              DirectorEventId::DutyCommence, getExpireValue() ) );
  }
}

void Sapphire::InstanceContent::sendForward()
{
  auto& server = Common::Service< World::WorldServer >::ref();
  for( const auto& playerIt : m_playerMap )
  {
    auto player = playerIt.second;
    server.queueForPlayer( player->getCharacterId(), makeActorControlSelf( player->getId(), DirectorUpdate, getDirectorId(),
                                                                              DirectorEventId::Forward, getExpireValue() ) );
  }
}

void Sapphire::InstanceContent::sendDutyReset()
{
  auto& server = Common::Service< World::WorldServer >::ref();
  for( const auto& playerIt : m_playerMap )
  {
    auto player = playerIt.second;
    server.queueForPlayer( player->getCharacterId(), makeActorControlSelf( player->getId(), DirectorUpdate, getDirectorId(),
                                                                           DirectorEventId::LoadingScreen, 3000 ) );
  }
}

void Sapphire::InstanceContent::sendVoteState()
{
  auto& server = Common::Service< World::WorldServer >::ref();
  for( const auto& playerIt : m_playerMap )
  {
    auto player = playerIt.second;
    server.queueForPlayer( player->getCharacterId(), makeActorControlSelf( player->getId(), DirectorUpdate, getDirectorId(),
                                                                              DirectorEventId::VoteState, m_voteState ) );
  }
}

void Sapphire::InstanceContent::sendStringendoMode( uint16_t mode )
{
  auto& server = Common::Service< World::WorldServer >::ref();
  for( const auto& playerIt : m_playerMap )
  {
    auto player = playerIt.second;
    server.queueForPlayer( player->getCharacterId(), makeActorControlSelf( player->getId(), DirectorUpdate, getDirectorId(),
                                                                              DirectorEventId::SetStringendoMode, mode ) );
  }
}

bool Sapphire::InstanceContent::hasPlayerPreviouslySpawned( Entity::Player& player ) const
{
  auto it = m_spawnedPlayers.find( player.getId() );
  return it != m_spawnedPlayers.end();
}

Sapphire::InstanceContentState Sapphire::InstanceContent::getState() const
{
  return m_state;
}

void Sapphire::InstanceContent::setState( InstanceContentState state )
{
  auto oldState = m_state;
  m_state = state;
  if( oldState != m_state )
    Common::Service< World::WorldServer >::ref().instanceEvents().stateChanged.publish( { *this, oldState, m_state } );
}

std::pair< Sapphire::Common::Vector3, float > Sapphire::InstanceContent::getEntrancePosition() const
{
  auto& exdData = Common::Service< Data::ExdData >::ref();
  auto& instanceObjectCache = Common::Service< InstanceObjectCache >::ref();
  auto contentInfo = exdData.getRow< Excel::InstanceContent >( m_instanceContentId );
  auto rect = instanceObjectCache.getEventRange( contentInfo->data().EntranceRect );

  Common::Vector3 pos{};
  float rot = PI / 2;
  if( rect )
  {
    const auto& transform = rect->header.Transformation;
    pos = { transform.Translation.x, transform.Translation.y, transform.Translation.z };
    rot = Util::eulerToDirection( { transform.Rotation.x, transform.Rotation.y, transform.Rotation.z } );
  }
  if( m_pEntranceEObj )
    pos = m_pEntranceEObj->getPos();
  return { pos, rot };
}

void Sapphire::InstanceContent::movePlayerToEntrance( Sapphire::Entity::Player& player )
{
  auto [ pos, rot ] = getEntrancePosition();
  if( m_pDungeon && m_pDungeon->getCheckpoint() )
    pos = *m_pDungeon->getCheckpoint();
  player.setRot( rot );
  player.setPos( pos );
}

void Sapphire::InstanceContent::onBeforePlayerZoneIn( Sapphire::Entity::Player& player )
{
  // remove any players from the instance who aren't bound on zone in
  if( !isPlayerBound( player.getId() ) )
    playerMgr().onExitInstance( player );

  // if a player has already spawned once inside this instance, don't move them if they happen to zone in again
  if( !hasPlayerPreviouslySpawned( player ) )
  {
    movePlayerToEntrance( player );
  }

  player.resetObjSpawnIndex();
}

Sapphire::Entity::EventObjectPtr Sapphire::InstanceContent::getEObjByName( const std::string& name )
{
  auto it = m_eventObjectMap.find( name );
  if( it == m_eventObjectMap.end() )
    return nullptr;

  return it->second;
}

Sapphire::Entity::EventObjectPtr Sapphire::InstanceContent::getEObjByBaseId( uint32_t baseId )
{
  for( auto& eobj : m_eventObjectMap )
    if( eobj.second->getBaseId() == baseId )
      return eobj.second;

  return nullptr;
}


Sapphire::Entity::EventObjectPtr Sapphire::InstanceContent::getEObjById( uint32_t eobjId )
{
  for( auto& eobj : m_eventIdToObjectMap )
    if( eobj.second->getId() == eobjId )
      return eobj.second;

  return nullptr;
}

void Sapphire::InstanceContent::onTalk( Sapphire::Entity::Player& player, uint32_t eventId, uint64_t actorId )
{
  // todo: handle exit (and maybe shortcut?) behaviour here

  /*auto it = m_eventIdToObjectMap.find( eventId );
  if( it == m_eventIdToObjectMap.end() )
    return;

  if( auto onTalk = it->second->getOnTalkHandler() )
    onTalk( player, it->second, getAsInstanceContent(), actorId );
  else
    PlayerMgr::sendDebug( player, "No onTalk handler found for interactable eobj with EObjID#{0}, eventId#{1}",
                          it->second->getObjectId(), eventId );*/
                        
  auto& scriptMgr = Common::Service< Scripting::ScriptMgr >::ref();
  scriptMgr.onTalk( player, actorId, eventId );
}

void
Sapphire::InstanceContent::onEnterTerritory( Entity::Player& player, uint32_t eventId, uint16_t param1, uint16_t param2 )
{
  auto& scriptMgr = Common::Service< Scripting::ScriptMgr >::ref();
  auto& eventMgr = Common::Service< World::Manager::EventMgr >::ref();
  scriptMgr.onInstanceEnterTerritory( *this, player, eventId, param1, param2 );
  if( m_pDungeon )
  {
    m_pDungeon->sendCoffers( player );
    m_pDungeon->sendLootRights( player );
  }

  if( !hasPlayerPreviouslySpawned( player ) )
  {
    m_spawnedPlayers.insert( player.getId() );
    eventMgr.playScene( player, getDirectorId(), DirectorSceneId::SetupEventArgsOnStart, NO_DEFAULT_CAMERA | CONDITION_CUTSCENE |
                        HIDE_HOTBAR | SILENT_ENTER_TERRI_BGM | SILENT_ENTER_TERRI_SE | SILENT_ENTER_TERRI_ENV |
                        DISABLE_STEALTH | 0x00100000 | LOCK_HUD | LOCK_HOTBAR | DISABLE_CANCEL_EMOTE,
                       { 0/*bgm*/, 0/*StringendoMode*/, 0/*Unknown*/, 0/*Option param*/, 0/*Unknown*/,
                        getOptionFlags()/*Option bitFlag*/ } );
  }
  else
  {
    eventMgr.playScene( player, getDirectorId(), DirectorSceneId::SetupEventArgsInProgress, NO_DEFAULT_CAMERA | HIDE_HOTBAR,
                        { getCurrentBGM()/*bgm*/, 0/*StringendoMode*/, 0/*Unknown*/, 0/*Option param*/,
                        0/*Unknown*/, getOptionFlags(),/*Option bitFlag*/ getExpireValue() /*Time remaining*/ } );
  }
}

void Sapphire::InstanceContent::setCurrentBGM( uint16_t bgmIndex )
{
  auto& server = Common::Service< World::WorldServer >::ref();
  m_currentBgm = bgmIndex;

  for( const auto& playerIt : m_playerMap )
  {
    auto player = playerIt.second;
    server.queueForPlayer( player->getCharacterId(),
      makeActorControlSelf( player->getId(), DirectorUpdate, getDirectorId(),
                                                 DirectorEventId::BGM, bgmIndex ) );
  }
}

void Sapphire::InstanceContent::setPlayerBGM( Sapphire::Entity::Player& player, uint16_t bgmId )
{
  auto& server = Common::Service< World::WorldServer >::ref();
  server.queueForPlayer( player.getCharacterId(), makeActorControlSelf( player.getId(), DirectorUpdate, getDirectorId(),
                                                                        DirectorEventId::BGM, bgmId ) );
}

uint16_t Sapphire::InstanceContent::getCurrentBGM() const
{
  return m_currentBgm;
}

void Sapphire::InstanceContent::setVoteState( bool state )
{
  m_voteState = state;
  sendVoteState();
}

bool Sapphire::InstanceContent::getVoteState() const
{
  return m_voteState;
}

bool Sapphire::InstanceContent::bindPlayer( uint32_t playerId, uint8_t partySize )
{
  if( !playerId || !partySize || m_instanceTerminate || isPlayerBound( playerId ) ||
      m_state == InstanceContentState::DutyFinished || m_state == InstanceContentState::Terminate )
    return false;

  if( !m_contentMemberType )
    m_contentMemberType = Common::Service< Data::ExdData >::ref().getRow< Excel::ContentMemberType >( m_contentFinderCondition->data().ContentMemberType );
  if( !m_contentMemberType )
    return false;

  size_t occupied = partySize;
  for( const auto& entry : m_partySizes )
    occupied += entry.second;
  if( occupied > m_contentMemberType->data().PartyMemberCount )
    return false;

  // Companions reserve places but have no client to acknowledge director initialization.
  m_partySizes[ playerId ] = partySize;
  m_boundPlayerIds.insert( playerId );
  return true;
}

bool Sapphire::InstanceContent::requestExit( uint32_t playerId )
{
  return m_exitingPlayers.insert( playerId ).second;
}

bool Sapphire::InstanceContent::isPlayerBound( uint32_t playerId ) const
{
  return m_boundPlayerIds.count( playerId ) > 0;
}

void Sapphire::InstanceContent::unbindPlayer( uint32_t playerId )
{
  m_exitingPlayers.erase( playerId );
  m_boundPlayerIds.erase( playerId );
  m_spawnedPlayers.erase( playerId );
  m_partySizes.erase( playerId );
  if( m_boundPlayerIds.empty() )
    m_instanceTerminate = true;
}

void Sapphire::InstanceContent::clearDirector( Entity::Player& player )
{
  sendDirectorClear( player );

  player.setDirectorInitialized( false );
  player.removeCondition( PlayerCondition::BoundByDuty );
}

uint32_t Sapphire::InstanceContent::getExpireValue()
{
  auto timeNow = Util::getTimeSeconds();
  auto remain = m_instanceExpireTime - timeNow;
  if( remain > static_cast< uint32_t >( m_instanceConfiguration->data().Time * 60 ) )
    return 0;
  return remain;
}

uint32_t Sapphire::InstanceContent::getOptionFlags()
{
  uint32_t bitFlag = 0;

  auto& exdData = Common::Service< Data::ExdData >::ref();
  auto contentInfo = exdData.getRow< Excel::ContentMemberType >( m_contentFinderCondition->data().ContentMemberType );

  if( contentInfo && contentInfo->data().PartyMemberCount == 1 )
    bitFlag |= 1;

  if( getVoteState() )
    bitFlag |= 4;

  bitFlag |= 0x80;

  return bitFlag;
}

void Sapphire::InstanceContent::terminate( uint8_t reason )
{
  if( reason == TerminateReason::TimeExpired || reason == TerminateReason::TimeLimitReached )
    sendDutyFailed( true );
  else
    sendDutyFailed( false );

  m_instanceTerminateTime = Util::getTimeMs();
  setState( InstanceContentState::Terminate );
}

void Sapphire::InstanceContent::clearEncounters()
{
  m_pControllerEncounter.reset();
  m_encounters.clear();
}

bool Sapphire::InstanceContent::isTerminationReady() const
{
  return m_instanceTerminate && m_boundPlayerIds.empty();
}

void Sapphire::InstanceContent::sendDutyFailed( bool force )
{
  auto& eventMgr = Common::Service< World::Manager::EventMgr >::ref();

  for( const auto& playerIt : m_playerMap )
  {
    auto player = playerIt.second;
    eventMgr.eventStart( *player, player->getId(), getDirectorId(), Event::EventHandler::EventType::GameProgress, 0, 0 );
    eventMgr.playScene( *player, getDirectorId(), DirectorSceneId::DutyFailed,
                        NO_DEFAULT_CAMERA | CONDITION_CUTSCENE |
                        HIDE_HOTBAR | SILENT_ENTER_TERRI_BGM | SILENT_ENTER_TERRI_SE | SILENT_ENTER_TERRI_ENV |
                        DISABLE_STEALTH | 0x00100000 | LOCK_HUD | LOCK_HOTBAR | DISABLE_CANCEL_EMOTE,
                        { 1 }, nullptr );
  }
}

void Sapphire::InstanceContent::setExpireValue( uint32_t value )
{
  m_instanceExpireTime = Util::getTimeSeconds() + value;
}

size_t Sapphire::InstanceContent::getInstancePlayerCount() const
{
  return m_boundPlayerIds.size();
}

std::set< uint32_t > Sapphire::InstanceContent::getSpawnedPlayerIds() const
{
  return m_spawnedPlayers;
}

void Sapphire::InstanceContent::setControllerEncounter( World::Encounter::EncounterPtr pEncounter )
{
  m_pControllerEncounter = pEncounter;
}

Sapphire::World::Encounter::EncounterPtr Sapphire::InstanceContent::getControllerEncounter()
{
  return m_pControllerEncounter;
}
