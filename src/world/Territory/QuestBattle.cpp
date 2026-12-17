
#include <Common.h>
#include <Logging/Logger.h>
#include <Util/Util.h>
#include <Util/UtilMath.h>
#include <Exd/ExdData.h>
#include <Network/CommonActorControl.h>
#include <Service.h>

#include <utility>

#include "Event/Director.h"
#include "Event/EventDefs.h"
#include "Script/ScriptMgr.h"

#include "Actor/Player.h"
#include "Actor/EventObject.h"
#include "Actor/BNpc.h"

#include "Network/PacketWrappers/ActorControlPacket.h"
#include "Network/PacketWrappers/ActorControlSelfPacket.h"

#include "WorldServer.h"
#include "Manager/PlayerMgr.h"
#include "Manager/EventMgr.h"
#include "Event/EventHandler.h"

#include "QuestBattle.h"
#include "Encounter/Encounter.h"

using namespace Sapphire::Common;
using namespace Sapphire::Network::Packets;
using namespace Sapphire::Network::Packets::WorldPackets::Server;
using namespace Sapphire::Network::ActorControl;
using namespace Sapphire::World::Manager;


Sapphire::QuestBattle::QuestBattle( std::shared_ptr< Excel::ExcelStruct< Excel::QuestBattle > > pBattleDetails,
                                    uint16_t territoryType, uint32_t guId,
                                    const std::string& internalName, const std::string& contentName,
                                    uint32_t questBattleId, uint32_t questId ) :
  Territory( static_cast< uint16_t >( territoryType ), guId, internalName, contentName ),
  Director( Event::Director::QuestBattle, questBattleId ),
  m_pBattleDetails( std::move( pBattleDetails ) ),
  m_questBattleId( questBattleId ),
  m_questId( questId ),
  m_state( Created ),
  m_instanceCommenceTime( 0 )
{

}

bool Sapphire::QuestBattle::init()
{
  if( !Territory::init() )
    return false;

  auto& scriptMgr = Common::Service< Scripting::ScriptMgr >::ref();
  if( !scriptMgr.onInstanceInit( *this ) || m_timelinePath.empty() )
  {
    Logger::warn( "Quest battle {} has no encounter timeline", m_questBattleId );
    return false;
  }

  return true;
}

uint32_t Sapphire::QuestBattle::getQuestBattleId() const
{
  return m_questBattleId;
}


std::shared_ptr< Excel::ExcelStruct< Excel::QuestBattle > > Sapphire::QuestBattle::getQuestBattleDetails() const
{
  return m_pBattleDetails;
}

void Sapphire::QuestBattle::onPlayerZoneIn( Entity::Player& player )
{
  Logger::debug( "QuestBattle::onPlayerZoneIn: Territory#{0}|{1}, Entity#{2}",
                 getGuId(), getTerritoryTypeId(), player.getId() );

  m_pPlayer = player.getAsPlayer();

  player.setCondition( PlayerCondition::BoundByDuty );

  sendDirectorInit( player );

}

void Sapphire::QuestBattle::onLeaveTerritory( Entity::Player& player )
{
  Logger::debug( "QuestBattle::onLeaveTerritory: Territory#{0}|{1}, Entity#{2}",
                 getGuId(), getTerritoryTypeId(), player.getId() );

  stopTimeline();
  m_encounters.clear();
  m_pPlayer.reset();
  clearDirector( player );
}

void Sapphire::QuestBattle::onEnterSceneFinish( Entity::Player& player )
{
  auto& eventMgr = Common::Service< World::Manager::EventMgr >::ref();
  eventMgr.eventStart( player, player.getId(), getDirectorId(), Event::EventHandler::GameProgress, 1, 0 );
  eventMgr.playScene( player, getDirectorId(),  60000, 0, { 0x40000 /*unmapped*/ } );
  setSequence( 2 );
}

void Sapphire::QuestBattle::onUpdate( uint64_t tickCount )
{
  if( !m_pPlayer )
    return;

  switch( m_state )
  {
    case Created:
    {


      if( !m_pPlayer->isLoadingComplete() ||
          !m_pPlayer->isDirectorInitialized() ||
          !m_pPlayer->isOnEnterEventDone() ||
          m_pPlayer->isInCutscene() )
        return;

      if( m_instanceCommenceTime == 0 )
      {
        m_instanceCommenceTime = tickCount + instanceStartDelay;
        return;
      }
      else if( tickCount < m_instanceCommenceTime )
        return;

      onEnterSceneFinish( *m_pPlayer );

      m_state = DutyInProgress;
      m_instanceExpireTime = tickCount + m_pBattleDetails->data().LimitTime * 60000ULL;
      try
      {
        auto definition = World::Encounter::EncounterDefinition::load( m_timelinePath );
        auto pEncounter = registerEncounterDefinition( definition, getAsQuestBattle() );
        pEncounter->init();
        pEncounter->start();
      }
      catch( const std::exception& e )
      {
        Logger::error( "Cannot start quest battle {}: {}", m_timelinePath, e.what() );
        fail();
      }
      break;
    }

    case DutyReset:
      break;

    case DutyInProgress:
      if( !m_pPlayer->isAlive() || tickCount >= m_instanceExpireTime )
      {
        fail();
        break;
      }
      updateBNpcs( tickCount );
      break;

    case DutyFinished:
      break;

    case DutyFailed:
    {
      if( getSequence() != 0xFE )
      {
        setSequence( 0xFE );
        m_instanceFailTime = tickCount;
      }

      if( ( static_cast< int64_t >( tickCount ) - static_cast< int64_t >( m_instanceFailTime ) ) > 6000 )
      {
        playerMgr().onExitInstance( *m_pPlayer );
        m_pPlayer.reset();
      }
      break;
    }
  }
  m_lastUpdate = tickCount;
}

void Sapphire::QuestBattle::onFinishLoading( Entity::Player& player )
{

}

void Sapphire::QuestBattle::onInitDirector( Entity::Player& player )
{
  auto& eventMgr = Common::Service< World::Manager::EventMgr >::ref();
  eventMgr.sendEventNotice( player, getDirectorId(), 0, 2, Util::getTimeSeconds(), 0x0708 );
  sendDirectorVars( player );
  player.setDirectorInitialized( true );
}

void Sapphire::QuestBattle::onDirectorSync( Entity::Player& player )
{
  auto& server = Common::Service< World::WorldServer >::ref();
  server.queueForPlayer( player.getCharacterId(), makeActorControlSelf( player.getId(), DirectorUpdate, getDirectorId(), 0x80000000, 1 ) );
}

void Sapphire::QuestBattle::setVar( uint8_t index, uint8_t value )
{
  setDirectorVar( index, value );
  sendDirectorVars( *m_pPlayer );
}

void Sapphire::QuestBattle::setSequence( uint8_t value )
{
  setDirectorSequence( value );
  sendDirectorVars( *m_pPlayer );
}

void Sapphire::QuestBattle::setFlags( uint8_t value )
{
  setDirectorFlags( value );
  sendDirectorVars( *m_pPlayer );
}

void Sapphire::QuestBattle::startQte()
{
  auto& server = Common::Service< World::WorldServer >::ref();
  server.queueForPlayer( m_pPlayer->getCharacterId(), makeActorControlSelf( m_pPlayer->getId(), DirectorUpdate, getDirectorId(), 0x8000000A ) );
}

void Sapphire::QuestBattle::startEventCutscene()
{
  auto& server = Common::Service< World::WorldServer >::ref();
  server.queueForPlayer( m_pPlayer->getCharacterId(), makeActorControlSelf( m_pPlayer->getId(), DirectorUpdate, getDirectorId(), 0x80000008 ) );
}

void Sapphire::QuestBattle::endEventCutscene()
{
  auto& server = Common::Service< World::WorldServer >::ref();
  server.queueForPlayer( m_pPlayer->getCharacterId(), makeActorControlSelf( m_pPlayer->getId(), DirectorUpdate, getDirectorId(), 0x80000009 ) );
}

void Sapphire::QuestBattle::onAddEObj( Entity::EventObjectPtr object )
{
  if( object->getName() != "none" )
    m_eventObjectMap[ object->getName() ] = object;

  auto& exdData = Common::Service< Data::ExdData >::ref();
  auto objData = exdData.getRow< Excel::EObj >( object->getBaseId() );
  if( objData )
    m_eventIdToObjectMap[ objData->data().EventHandler ] = object;
  else
    Logger::error( "InstanceContent::onAddEObj Territory " +
                   m_internalName + ": No EObj data found for EObj with ID: " +
                   std::to_string( object->getBaseId() ) );
}

void Sapphire::QuestBattle::onEventHandlerOrder( Entity::Player& player, uint32_t arg0, uint32_t arg1, uint32_t arg2,
                                                 uint32_t arg3, uint32_t arg4 )
{

}

Sapphire::Event::Director::DirectorState Sapphire::QuestBattle::getState() const
{
  return m_state;
}

void Sapphire::QuestBattle::onBeforePlayerZoneIn( Sapphire::Entity::Player& player )
{
  player.setRot( PI );
  player.setPos( { 0.f, 0.f, 0.f } );

  auto& scriptMgr = Common::Service< Scripting::ScriptMgr >::ref();
  scriptMgr.onPlayerSetup( *this, player );

  player.resetObjSpawnIndex();

  player.setDirectorId( getDirectorId() );
}

Sapphire::Entity::EventObjectPtr Sapphire::QuestBattle::getEObjByName( const std::string& name )
{
  auto it = m_eventObjectMap.find( name );
  if( it == m_eventObjectMap.end() )
    return nullptr;

  return it->second;
}

void Sapphire::QuestBattle::onTalk( Sapphire::Entity::Player& player, uint32_t eventId, uint64_t actorId )
{
  // todo: handle exit (and maybe shortcut?) behaviour here

  auto it = m_eventIdToObjectMap.find( eventId );
  if( it == m_eventIdToObjectMap.end() )
    return;

  if( auto onTalkHandler = it->second->getOnTalkHandler() )
    onTalkHandler( player, it->second, getAsQuestBattle(), actorId );
  else
    PlayerMgr::sendDebug( player, "No onTalk handler found for interactable eobj with EObjID#{0}, eventId#{1}",
                          it->second->getBaseId(), eventId );
}

void
Sapphire::QuestBattle::onEnterTerritory( Entity::Player& player, uint32_t eventId, uint16_t param1, uint16_t param2 )
{
  if( eventId != getDirectorId() || m_state != Created )
    return;

  if( !m_introScene )
  {
    player.setOnEnterEventDone( true );
    return;
  }

  auto& eventMgr = Common::Service< World::Manager::EventMgr >::ref();
  eventMgr.playScene( player, eventId, m_introScene, NO_DEFAULT_CAMERA | CONDITION_CUTSCENE | HIDE_HOTBAR |
                                        SILENT_ENTER_TERRI_ENV | SILENT_ENTER_TERRI_BGM | SILENT_ENTER_TERRI_SE |
                                        DISABLE_STEALTH | LOCK_HUD | LOCK_HOTBAR | DISABLE_CANCEL_EMOTE,
    []( Entity::Player& player, const Event::SceneResult& result )
    {
      player.setOnEnterEventDone( true );
    } );
}

void Sapphire::QuestBattle::clearDirector( Entity::Player& player )
{
  sendDirectorClear( player );

  player.setDirectorInitialized( false );
  player.removeCondition( PlayerCondition::BoundByDuty );
}

void Sapphire::QuestBattle::setTimeline( const std::string& path, uint16_t introScene )
{
  m_timelinePath = path;
  m_introScene = introScene;
}

void Sapphire::QuestBattle::stopTimeline()
{
  if( m_timelinePath.empty() )
    return;

  for( const auto& [ name, pEncounter ] : m_encounters )
  {
    pEncounter->setStatus( World::Encounter::EncounterStatus::UNINITIALIZED );
    pEncounter->removeBNpcs( true );
  }
}

void Sapphire::QuestBattle::playTransition( uint16_t scene, uint8_t sequence )
{
  if( !m_pPlayer || m_state != DutyInProgress )
    return;

  auto& eventMgr = Common::Service< World::Manager::EventMgr >::ref();
  eventMgr.eventStart( *m_pPlayer, m_pPlayer->getId(), getDirectorId(), Event::EventHandler::GameProgress, 1, 0 );
  eventMgr.playScene( *m_pPlayer, getDirectorId(), scene, HIDE_HOTBAR | CONDITION_CUTSCENE | NO_DEFAULT_CAMERA,
    [ this, sequence ]( Entity::Player& player, const Event::SceneResult& result )
    {
      if( m_state == DutyInProgress && m_pPlayer.get() == &player )
        setSequence( sequence );
    } );
}

void Sapphire::QuestBattle::success( uint16_t scene )
{
  if( !m_pPlayer || m_state != DutyInProgress )
    return;

  m_state = DutyFinished;
  stopTimeline();
  auto& eventMgr = Common::Service< World::Manager::EventMgr >::ref();
  eventMgr.eventStart( *m_pPlayer, m_pPlayer->getId(), getDirectorId(), Event::EventHandler::GameProgress, 1, 0 );
  eventMgr.playScene( *m_pPlayer, getDirectorId(), 60001, 0x40000,
    [ this, scene, &eventMgr ]( Entity::Player& player, const Event::SceneResult& result )
    {
      eventMgr.eventFinish( player, getDirectorId(), 1 );
      if( !scene )
      {
        completeDuty( player );
        return;
      }

      eventMgr.eventStart( player, player.getId(), getDirectorId(), Event::EventHandler::GameProgress, 1, 0 );
      eventMgr.playScene( player, getDirectorId(), scene, HIDE_HOTBAR | NO_DEFAULT_CAMERA,
        [ this, &eventMgr ]( Entity::Player& player, const Event::SceneResult& result )
        {
          eventMgr.eventFinish( player, getDirectorId(), 1 );
          completeDuty( player );
        } );
    } );
}

void Sapphire::QuestBattle::completeDuty( Entity::Player& player )
{
  if( m_state != DutyFinished || m_pPlayer.get() != &player )
    return;

  Common::Service< Scripting::ScriptMgr >::ref().onDutyComplete( *this, player );
  playerMgr().onExitInstance( player );
}

void Sapphire::QuestBattle::fail()
{
  if( m_state != DutyInProgress )
    return;

  m_state = DutyFailed;
  stopTimeline();
}

uint32_t Sapphire::QuestBattle::getQuestId() const
{
  // Some quest battles reference an event handler instead of the initiating quest.
  return m_questId;
}

uint32_t Sapphire::QuestBattle::getCountEnemyBNpc()
{
  uint32_t count = 0;
  for( const auto& bnpcIt : m_bNpcMap )
  {
    if( bnpcIt.second->getEnemyType() == 4 && bnpcIt.second->isAlive() )
      count++;
  }
  return count;
}

Sapphire::Entity::PlayerPtr Sapphire::QuestBattle::getPlayerPtr()
{
  return m_pPlayer;
}
