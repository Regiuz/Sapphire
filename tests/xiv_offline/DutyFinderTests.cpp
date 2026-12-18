#include "TestSuites.h"

#include <Exd/ExdData.h>
#include <Logging/Logger.h>
#include <Service.h>
#include <Util/Util.h>
#include "Actor/Player.h"
#include "ContentFinder/ContentFinder.h"
#include "Manager/PartyMgr.h"
#include "Manager/EventMgr.h"
#include "Manager/PlayerMgr.h"
#include "Manager/TaskMgr.h"
#include "Manager/TerritoryMgr.h"
#include "Territory/InstanceContent.h"
#include "xiv_offline/OfflineDuty.h"
#include "xiv_offline/OfflineParty.h"
#include "xiv_offline/OfflinePartyInternal.h"

using namespace Sapphire;
using namespace Sapphire::World;

namespace
{
  void move()
  {
    auto& tasks = Common::Service< Manager::TaskMgr >::ref();
    const auto now = Common::Util::getTimeMs();
    tasks.update( now );
    tasks.update( now + 1100 );
  }

  bool checkProgress()
  {
    auto pPlayer = Entity::make_Player();
    auto& progress = pPlayer->getDutyProgress();
    struct Entry {
      uint16_t quest;
      uint16_t territory;
      uint16_t condition;
      uint16_t content;
      uint8_t seq;
      uint8_t next;
      uint16_t destination{ 0 };
    };
    const Entry entries[] = {
      { 675, 157, 4, 4, 3, 255 }, { 677, 164, 2, 2, 2, 255 }, { 660, 161, 3, 3, 3, 4 }, { 343, 202, 56, 20001, 4, 5 },
      { 514, 169, 1, 1, 2, 3, 153 }, { 801, 166, 6, 6, 2, 3, 148 }, { 832, 158, 8, 8, 3, 4 }, { 857, 206, 57, 20002, 2, 255, 139 }
    };
    auto& exd = Common::Service< Data::ExdData >::ref();
    for( const auto& entry : entries )
    {
      auto pType = exd.getRow< Excel::TerritoryType >( entry.territory );
      auto pCondition = exd.getRow< Excel::ContentFinderCondition >( entry.condition );
      if( !pType || !pCondition || pType->data().ContentFinderConditionId != entry.condition || pCondition->data().InstanceContentId != entry.content )
      {
        Logger::error( "Duty lookup for {} gave condition {}", entry.territory, pType ? pType->data().ContentFinderConditionId : 0 );
        return false;
      }
      auto& quest = pPlayer->getQuestByIndex( 0 );
      quest = Quest( entry.quest, entry.seq - 1, 0 );
      progress.restore( *pPlayer );
      if( progress.isUnlocked( entry.content ) || progress.complete( *pPlayer, entry.content ) )
        return false;
      quest.setSeq( entry.seq );
      pPlayer->updateQuest( quest );
      if( !progress.isUnlocked( entry.content ) || progress.isCleared( entry.content ) ||
          !progress.complete( *pPlayer, entry.content ) || quest.getSeq() != entry.next ||
          progress.complete( *pPlayer, entry.content ) ||
          ( entry.destination && pPlayer->getPrevTerritoryTypeId() != entry.destination ) )
        return false;
    }

    DutyProgress restored;
    pPlayer->getQuestByIndex( 0 ) = Quest( 675, 3, 0 );
    restored.restore( *pPlayer );
    if( !restored.isUnlocked( 4 ) || restored.isCleared( 4 ) )
      return false;
    pPlayer->getQuestByIndex( 0 ) = Quest( 675, 255, 0 );
    restored.restore( *pPlayer );
    if( !restored.isCleared( 4 ) )
      return false;

    DutyProgress loaded;
    loaded.load( { progress.unlocks().begin(), progress.unlocks().end() }, { progress.clears().begin(), progress.clears().end() } );
    for( const auto& entry : entries )
      if( !loaded.isUnlocked( entry.content ) || !loaded.isCleared( entry.content ) )
        return false;
    if( loaded.unlocks()[ 28 ] != 175 || loaded.clears()[ 56 ] != 3 || loaded.isUnlocked( 5 ) ||
        loaded.isUnlocked( 0 ) || loaded.isCleared( 20043 ) || loaded.isUnlocked( 47 ) )
      return false;
    Logger::info( "Duty territory links, unlock sequences, completion and save flags passed" );
    return true;
  }
}// namespace

bool Tests::testDutyFinder( Entity::Player& player )
{
  using namespace OfflinePartyDetail;
  if( !checkProgress() )
    return false;

  auto& mgr = Common::Service< Manager::TerritoryMgr >::ref();
  auto& parties = Common::Service< Manager::PartyMgr >::ref();
  auto& finder = Common::Service< World::ContentFinder >::ref();
  auto pStart = mgr.getTerritoryByGuId( player.getTerritoryId() );
  auto& progress = player.getDutyProgress();
  finder.accept( player );
  finder.withdraw( player );
  finder.registerContentRequest( player, 157, 1 );
  if( finder.isQueued( player ) )
    return false;
  progress.unlock( player, 4 );
  progress.unlock( player, 20001 );
  finder.registerContentRequest( player, 157, 0 );
  if( finder.isQueued( player ) )
    return false;
  finder.registerContentRequest( player, 157, 1 );
  if( !player.hasCondition( Common::PlayerCondition::WaitingForDutyFinder ) )
    return false;
  finder.update();
  if( !finder.isQueued( player ) || player.hasCondition( Common::PlayerCondition::WaitingForDutyFinder ) ||
      player.hasCondition( Common::PlayerCondition::WaitingForDuty ) )
    return false;
  finder.withdraw( player );
  finder.accept( player );
  if( finder.isQueued( player ) || player.hasCondition( Common::PlayerCondition::WaitingForDuty ) )
    return false;

  // A repeat clear should advance a reaccepted quest without granting another first-clear bonus.
  progress.unlock( player, 2 );
  if( !progress.complete( player, 2 ) )
    return false;
  auto& quest = player.getQuestByIndex( 0 );
  quest = Quest( 677, 2, 0 );
  finder.registerContentRequest( player, 164, 1 );
  finder.update();
  finder.accept( player );
  finder.update();
  move();
  auto pSoloZone = mgr.getTerritoryByGuId( player.getTerritoryId() );
  auto pSolo = pSoloZone ? pSoloZone->getAsInstanceContent() : nullptr;
  if( !pSolo || pSolo->getInstanceContentId() != 2 || player.getPartyId() )
    return false;
  player.setLoadingComplete( true );
  player.removeCondition( Common::PlayerCondition::BetweenAreas );
  pSolo->setState( InstanceContentState::DutyFinished );
  pSolo->updateState( Common::Util::getTimeMs() );
  if( quest.getSeq() != 255 )
    return false;
  quest.setSeq( 2 );
  pSolo->sendDutyComplete();
  if( quest.getSeq() != 2 )
    return false;
  quest = Quest();
  Common::Service< Manager::PlayerMgr >::ref().onExitInstance( player );
  move();
  if( !pSolo->isTerminationReady() || player.getTerritoryId() != pStart->getGuId() )
    return false;
  mgr.removeTerritoryInstance( pSolo->getGuId() );
  player.setLoadingComplete( true );
  player.removeCondition( Common::PlayerCondition::BetweenAreas );
  OfflineParty::logout( player );
  Logger::info( "Solo transfer and one-time quest credit for a repeat clear passed" );

  const auto path = partyFolder + std::to_string( player.getCharacterId() );
  Common::OfflineRoster::Lineup team{};
  for( size_t i = 0; i < team.size(); ++i )
  {
    const auto job = Common::OfflineRoster::starters[ i + 1 ];
    team[ i ] = { job, 1, true, Common::OfflineRoster::suggestions[ i ] };
    persist( path + "-" + std::to_string( i ) + "-" + std::to_string( job ) + ".progress", "25 0" );
  }
  persist( path + ".party", Common::OfflineRoster::write( team ) );
  OfflineParty::update( player, 1000 );
  auto pParty = parties.getParty( player.getPartyId() );
  DutyParty party;
  if( !pParty || pParty->PartyCount != 8 || !OfflineDuty::selectParty( player, 4, false, party ).empty() ||
      party.size() != 4 || party.tanks != 1 || party.damage != 2 || party.healers != 1 )
    return false;
  // The owner tanks. Prefer the conjurer, thaumaturge and arcanist over earlier damage slots.
  const Common::OfflineRoster::Parties preferred{ 0x70, 0x7f };
  persist( path + ".parties", preferred.write() );
  if( !OfflineDuty::selectParty( player, 4, false, party ).empty() || party.slots != preferred.light )
    return false;
  persist( path + ".parties", "0 0" );
  Logger::info( "Duty eligibility, undersized registration, withdrawal and preferred party composition passed" );

  finder.registerContentRequest( player, 202, 0 );
  finder.update();
  OfflineParty::handleCommand( player, "!vparty dismiss 5" );
  finder.accept( player );
  finder.update();
  if( finder.isQueued( player ) || player.hasCondition( Common::PlayerCondition::BetweenAreas ) )
    return false;
  OfflineParty::handleCommand( player, "!vparty call 5" );
  finder.registerContentsRequest( player, { 0, 161, 157 } );
  finder.update();
  if( !finder.isQueued( player ) || player.hasCondition( Common::PlayerCondition::WaitingForDutyFinder ) ||
      player.hasCondition( Common::PlayerCondition::WaitingForDuty ) )
    return false;
  finder.accept( player );
  if( !player.hasCondition( Common::PlayerCondition::WaitingForDuty ) )
    return false;
  finder.accept( player );
  finder.update();
  if( finder.isQueued( player ) || player.hasCondition( Common::PlayerCondition::WaitingForDuty ) ||
      !player.hasCondition( Common::PlayerCondition::BetweenAreas ) || pParty->PartyCount != 4 )
    return false;
  OfflineParty::handleCommand( player, "!vparty call" );
  if( pParty->PartyCount != 4 )
    return false;
  Logger::info( "Duty confirmation, stale invitation and party reservation passed" );

  move();
  auto pZone = mgr.getTerritoryByGuId( player.getTerritoryId() );
  auto pInstance = pZone ? pZone->getAsInstanceContent() : nullptr;
  if( !pInstance || pInstance->getInstanceContentId() != 4 || !pInstance->isPlayerBound( player.getId() ) ||
      pInstance->bindPlayer( player.getId() + 1 ) || player.getEffectiveLevel() != 18 ||
      !player.hasCondition( Common::PlayerCondition::BoundByDuty ) )
    return false;
  player.setLoadingComplete( true );
  player.removeCondition( Common::PlayerCondition::BetweenAreas );
  OfflineParty::update( player, 2000 );
  for( const auto id : pParty->MemberId )
  {
    if( !id )
      continue;
    auto member = Common::Service< Manager::PlayerMgr >::ref().getPlayer( id );
    if( !member || member->getTerritoryId() != pInstance->getGuId() || member->getEffectiveLevel() != 18 || !member->hasCondition( Common::PlayerCondition::BoundByDuty ) )
      return false;
  }
  Logger::info( "Duty transfer and level sync passed" );

  const auto now = Common::Util::getTimeMs();
  auto& events = Common::Service< Manager::EventMgr >::ref();
  events.eventStart( player, player.getId(), pInstance->getDirectorId(), Event::EventHandler::GameProgress, 0, 0 );
  pInstance->onEnterTerritory( player, pInstance->getDirectorId(), 0, 0 );
  events.eventFinish( player, pInstance->getDirectorId(), 1 );
  player.setDirectorInitialized( true );
  pInstance->updateState( now );
  pInstance->updateState( now + 1500 );
  if( pInstance->getState() != InstanceContentState::DutyInProgress )
  {
    Logger::error( "Duty did not start with one client and three companions" );
    return false;
  }
  player.die();
  pInstance->updateState( now + 2000 );
  pInstance->updateState( now + 10000 );
  if( pInstance->getState() != InstanceContentState::DutyInProgress )
    return false;
  pInstance->updateState( now + 14000 );
  if( pInstance->getState() != InstanceContentState::DutyReset )
    return false;
  pInstance->updateState( now + 14100 );
  pInstance->updateState( now + 17200 );
  move();
  player.setLoadingComplete( true );
  player.setDirectorInitialized( true );
  player.removeCondition( Common::PlayerCondition::BetweenAreas );
  OfflineParty::update( player, 2500 );
  pInstance->updateState( now + 22300 );
  if( !player.isAlive() || pInstance->getState() != InstanceContentState::DutyInProgress ||
      !pInstance->isPlayerBound( player.getId() ) || !player.hasCondition( Common::PlayerCondition::BoundByDuty ) ||
      player.getTerritoryId() != pInstance->getGuId() || pParty->PartyCount != 4 || progress.isCleared( 4 ) )
    return false;
  Logger::info( "Duty start, resurrection window, wipe, re-entry and reservation passed" );

  auto& players = Common::Service< Manager::PlayerMgr >::ref();
  players.onExitInstance( player );
  players.onExitInstance( player );
  move();
  if( player.getTerritoryId() != pStart->getGuId() || player.hasCondition( Common::PlayerCondition::BoundByDuty ) ||
      !pInstance->isTerminationReady() || progress.isCleared( 4 ) || pParty->PartyCount != 8 )
    return false;
  player.setLoadingComplete( true );
  player.removeCondition( Common::PlayerCondition::BetweenAreas );
  OfflineParty::update( player, 3000 );
  mgr.removeTerritoryInstance( pInstance->getGuId() );
  Logger::info( "Duty exit, original roster and instance cleanup passed" );

  finder.registerContentRequest( player, 202, 0 );
  finder.update();
  finder.accept( player );
  finder.update();
  const auto ids = mgr.getInstanceContentIdList( 20001 );
  if( ids.size() != 1 || pParty->PartyCount != 4 )
    return false;
  auto pTrial = mgr.getTerritoryByGuId( ids.front() )->getAsInstanceContent();
  if( !pTrial || !pTrial->isPlayerBound( player.getId() ) )
    return false;
  OfflineParty::logout( player );
  player.setConnected( false );
  move();
  if( !pTrial->isTerminationReady() || player.getTerritoryId() != pStart->getGuId() || progress.isCleared( 20001 ) )
    return false;
  mgr.removeTerritoryInstance( pTrial->getGuId() );
  pStart->removeActor( player.getAsPlayer() );
  Logger::info( "Trial disconnect before transfer released the reservation" );
  return true;
}
