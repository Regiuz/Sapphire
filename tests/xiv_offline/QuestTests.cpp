#include "TestSuites.h"
#include "Action/Action.h"
#include "Notifications/PlayerEvents.h"

#include <Actor/Player.h>
#include <Actor/BNpc.h>
#include <Logging/Logger.h>
#include <Service.h>
#include <Util/Util.h>
#include <Actor/EventObject.h>
#include <Encounter/Encounter.h>
#include <Event/EventDefs.h>
#include <Manager/EventMgr.h>
#include <Manager/QuestMgr.h>
#include <Manager/TerritoryMgr.h>
#include <Script/ScriptMgr.h>
#include <Territory/QuestBattle.h>

using namespace Sapphire;
using namespace Sapphire::World;

namespace Sapphire::World::Tests
{
  bool testQuestBattle( uint32_t questId, uint16_t battleId, bool wipe )
  {
    auto& mgr = Common::Service< Manager::TerritoryMgr >::ref();
    auto& events = Common::Service< Manager::EventMgr >::ref();
    auto& scripts = Common::Service< Scripting::ScriptMgr >::ref();
    auto failed = [ & ]( int line ) {
      Logger::error( "Quest battle {} smoke check failed at line {}", battleId, line );
      return false;
    };
    auto pZone = mgr.createQuestBattle( questId, battleId );
    auto pBattle = pZone ? pZone->getAsQuestBattle() : nullptr;
    if( !pBattle || pBattle->getQuestId() != questId )
      return failed( __LINE__ );

    struct TestPlayer : Entity::Player {
      TestPlayer()
      {
        m_maxHp = 100;
        m_maxMp = 100;
      }
    };
    auto pPlayer = std::make_shared< TestPlayer >();
    pPlayer->setId( 0x10000001 );
    pPlayer->setTerritoryId( pBattle->getGuId() );
    pPlayer->setTerritoryTypeId( pBattle->getTerritoryTypeId() );
    pPlayer->setHp( 100 );
    pPlayer->setLoadingComplete( true );
    const bool leia = battleId == 14;
    const uint8_t entry = leia ? 3 : 2;
    auto& quest = pPlayer->getQuestByIndex( 0 );
    quest = World::Quest( static_cast< uint16_t >( questId ), entry, 0 );

    const auto director = pBattle->getDirectorId();
    pBattle->onBeforePlayerZoneIn( *pPlayer );
    pBattle->onPlayerZoneIn( *pPlayer );
    pBattle->onInitDirector( *pPlayer );
    events.eventStart( *pPlayer, pPlayer->getId(), director, Event::EventHandler::EnterTerritory, 1, 0 );
    pBattle->onEnterTerritory( *pPlayer, director, 0, 0 );
    auto scene = [ & ]( uint16_t id ) {
      events.handleReturnEventScene( *pPlayer, director, id, 0, 0, {} );
    };
    scene( 1 );
    auto now = Common::Util::getTimeMs();
    pBattle->onUpdate( now );
    now += pBattle->instanceStartDelay;
    pBattle->onUpdate( now );
    scene( 60000 );
    auto pEncounter = pBattle->getEncounter( leia ? "LeiasLegacy" : "ToGuardaGuardian" );
    if( !pEncounter || pBattle->getState() != Event::Director::DutyInProgress )
      return failed( __LINE__ );
    auto advance = [ & ]( uint64_t delta = 100 ) {
      now += delta;
      pEncounter->update( now );
    };
    auto actor = [ & ]( uint32_t layout ) { return pEncounter->getBNpc( layout ); };
    auto defeat = [ & ]( std::initializer_list< uint32_t > layouts ) {
      for( auto layout : layouts )
      {
        auto pNpc = actor( layout );
        if( !pNpc )
          return false;
        pNpc->setHp( 0 );
      }
      return true;
    };
    advance();
    if( leia )
    {
      auto pAlly = actor( 4097283 );
      if( !pAlly || pAlly->getBNpcNameId() != 752 || !actor( 2319770 ) ||
          actor( 2319770 )->hateListGetHighest() != pPlayer ||
          !actor( 2319771 ) || actor( 2319771 )->hateListGetHighest() != pAlly )
        return failed( __LINE__ );
      if( wipe )
      {
        pAlly->setHp( 0 );
        advance();
      }
      else
      {
        pAlly->setHp( 320 );
        advance( 1200 );
        if( !pAlly->getCurrentAction() || pAlly->getCurrentAction()->getId() != 120 )
          return failed( __LINE__ );
        if( !defeat( { 2319770, 2319771, 2319772 } ) )
          return failed( __LINE__ );
        advance();
        if( pBattle->getState() != Event::Director::DutyInProgress )
          return failed( __LINE__ );
        if( !defeat( { 2319773 } ) )
          return failed( __LINE__ );
        advance();
        if( pAlly->getCurrentAction() )
          return failed( __LINE__ );
      }
    }
    else
    {
      if( !actor( 4089289 ) || !actor( 4089300 ) || actor( 4089289 )->hateListGetHighest() != actor( 4089300 ) ||
          actor( 3803263 ) || actor( 3854784 ) )
        return failed( __LINE__ );
      if( !wipe )
      {
        if( !defeat( { 4089296, 4089297, 4089298, 4089292, 4089293, 4089294 } ) )
          return failed( __LINE__ );
        advance();
        if( !actor( 3803263 ) || actor( 4089330 ) )
          return failed( __LINE__ );
        if( !defeat( { 3803263, 3803264, 4089325, 3803269, 3803267, 3803268 } ) )
          return failed( __LINE__ );
        advance();
        advance();
        if( actor( 4089330 ) )
          return failed( __LINE__ );
        advance( 3000 );
        if( !actor( 4089330 ) )
          return failed( __LINE__ );
      }
      actor( 4089289 )->setHp( 0 );
      advance();
      advance();
      if( !pPlayer->getEvent( director ) || !pBattle->getBNpcs().empty() || pBattle->getSequence() == 7 )
        return failed( __LINE__ );
      scene( 6 );
      advance();
      if( pBattle->getSequence() != 7 || !actor( 4089338 ) || !actor( 3854784 ) || actor( 4018837 ) )
        return failed( __LINE__ );
      if( wipe )
      {
        pPlayer->setHp( 0 );
        pBattle->onUpdate( now );
      }
      else
      {
        actor( 4089338 )->setHp( 0 );
        advance();
        if( !actor( 4018837 ) || !actor( 4018839 ) || actor( 4018837 )->hateListGetHighest() != actor( 3854784 ) )
          return failed( __LINE__ );
        actor( 3854784 )->setHp( 0 );
        advance();
      }
    }

    if( quest.getSeq() != entry || !pBattle->getBNpcs().empty() )
      return failed( __LINE__ );
    if( wipe )
    {
      pBattle->onUpdate( now + 100 );
      if( pBattle->getState() != Event::Director::DutyFailed || pBattle->getSequence() != 0xfe )
        return failed( __LINE__ );
    }
    else
    {
      if( pBattle->getState() != Event::Director::DutyFinished || !pPlayer->getEvent( director ) )
        return failed( __LINE__ );
      scene( 60001 );
      // Exercise the completion callback without queuing a world transfer for the test player.
      if( !pPlayer->getEvent( director ) || !scripts.onDutyComplete( *pBattle, *pPlayer ) || quest.getSeq() != entry + 1 )
        return failed( __LINE__ );
      events.eventFinish( *pPlayer, director, 1 );
    }
    pBattle->onLeaveTerritory( *pPlayer );
    if( !wipe )
    {
      auto pShroud = mgr.getTerritoryByTypeId( 148 );
      if( !pShroud )
        return failed( __LINE__ );
      pPlayer->setTerritoryId( pShroud->getGuId() );
      pPlayer->setTerritoryTypeId( pShroud->getTerritoryTypeId() );
      if( leia )
      {
        events.eventStart( *pPlayer, 3857282, questId, Event::EventHandler::Talk, 0, 0 );
        scripts.onTalk( *pPlayer, 3857282, questId );
        events.handleReturnEventScene( *pPlayer, questId, 11, 0, 0, {} );
        if( quest.getSeq() != 5 || quest.getUI8BH() != 1 )
          return failed( __LINE__ );
      }
      else
      {
        events.eventStart( *pPlayer, pPlayer->getId(), questId, Event::EventHandler::EnterTerritory, 0, 148 );
        scripts.onEnterTerritory( *pPlayer, questId, 0, 0 );
        events.handleReturnEventScene( *pPlayer, questId, 20, 0, 0, {} );
        if( quest.getSeq() != 255 )
          return failed( __LINE__ );
      }
    }
    Logger::info( "Quest battle {} timeline {} passed", battleId, wipe ? "failure" : "retry and completion" );
    return pBattle->getEncounters().empty() && !pBattle->getPlayerPtr();
  }

  bool testGridaniaQuests( Sapphire::Territory& zone )
  {
    auto& scripts = Common::Service< Scripting::ScriptMgr >::ref();
    auto& events = Common::Service< Manager::EventMgr >::ref();
    auto pPlayer = Entity::make_Player();
    pPlayer->setId( 0x10000001 );
    pPlayer->setTerritoryId( zone.getGuId() );
    pPlayer->setTerritoryTypeId( zone.getTerritoryTypeId() );
    pPlayer->setHp( 100 );

    // Seed the slot in memory and decline the reward to avoid inserting or deleting a saved quest.
    auto& quest = pPlayer->getQuestByIndex( 0 );
    auto interact = [ & ]( uint32_t actor, uint16_t scene, uint32_t result = 0 ) {
      const uint32_t eventId = 0x10000 | quest.getId();
      events.eventStart( *pPlayer, actor, eventId, Event::EventHandler::Talk, 0, 0 );
      if( !scripts.onTalk( *pPlayer, actor, eventId ) )
        return false;
      if( auto pAction = pPlayer->getCurrentAction() )
      {
        pAction->execute();
        pPlayer->setCurrentAction( nullptr );
      }
      const auto pEvent = pPlayer->getEvent( eventId );
      const bool played = pEvent && pEvent->hasPlayedScene();
      if( played )
        events.handleReturnEventScene( *pPlayer, eventId, scene, 0, 1, { result } );
      else
        events.checkEvent( *pPlayer, eventId );
      return played;
    };
    auto kill = [ & ]( uint32_t base, uint32_t name, uint8_t count ) {
      auto pInfo = std::make_shared< Common::BNpcCacheEntry >();
      pInfo->BaseId = base;
      pInfo->NameId = name;
      pInfo->Level = 10;
      auto pEnemy = std::make_shared< Entity::BNpc >( 0x4ffffffe, pInfo, zone, 100, Common::Enemy );
      for( uint8_t i = 0; i < count; ++i )
        scripts.onBNpcKill( { *pPlayer, *pEnemy } );
    };

    struct Delivery {
      uint16_t questId;
      uint32_t giver;
      uint32_t recipient;
      uint32_t enemy;
      uint8_t required;
    };
    const Delivery deliveries[] =
            {
                    { 98, 1146918, 1146918, 32, 4 },
                    { 128, 1145504, 1145816, 43, 8 },
                    { 156, 1145876, 1145876, 22, 6 },
                    { 157, 1145877, 1145877, 10, 6 },
    };
    for( const auto& delivery : deliveries )
    {
      quest = World::Quest( delivery.questId, 0, 0 );
      if( !interact( delivery.giver, 0, 1 ) || quest.getSeq() != 1 )
        return false;
      kill( delivery.enemy, delivery.enemy, delivery.required - 1 );
      if( quest.getSeq() != 1 || quest.getUI8AL() != delivery.required - 1 || quest.getUI8BH() != quest.getUI8AL() )
        return false;
      kill( delivery.enemy, delivery.enemy, 2 );
      if( quest.getSeq() != 255 || quest.getUI8BH() != delivery.required || quest.getUI8AL() ||
          !interact( delivery.recipient, 1, 1 ) || !pPlayer->getEvent( 0x10000 | delivery.questId ) )
        return false;
      events.handleReturnEventScene( *pPlayer, 0x10000 | delivery.questId, 100, 0, 1, { 0 } );
      if( quest.getSeq() != 255 || pPlayer->getEventCount() )
        return false;
    }
    // The old Eggs over Queasy script reached the reward with only the kill counter set.
    quest = World::Quest( 128, 255, 0 );
    quest.setUI8AL( 7 );
    if( !interact( 1145816, 1 ) || quest.getUI8BH() != 8 || quest.getUI8AL() || !pPlayer->getEvent( 65664 ) )
      return false;
    events.handleReturnEventScene( *pPlayer, 65664, 99, 0, 0, {} );
    Logger::info( "Gridania hunt deliveries, saved egg count and reward cancellation passed" );

    quest = World::Quest( 376, 1, 0 );
    const auto briefing = quest;
    kill( 771, 218, 4 );
    if( quest != briefing )
      return false;
    quest.setSeq( 2 );
    if( quest == briefing )
      return false;
    kill( 771, 218, 4 );
    if( quest.getSeq() != 255 )
      return false;

    quest = World::Quest( 195, 1, 0 );
    if( !interact( 2552655, 1 ) || quest.getSeq() != 255 || quest.getUI8BH() != 1 ||
        !interact( 1146933, 2 ) || !pPlayer->getEvent( 65731 ) )
      return false;
    events.handleReturnEventScene( *pPlayer, 65731, 97, 0, 0, {} );

    quest = World::Quest( 125, 1, 0 );
    kill( 142, 605, 1 );
    if( quest.getUI8AL() || !interact( 1450121, 1 ) || interact( 1450121, 1 ) || quest.getUI8BH() != 1 )
      return false;
    kill( 142, 120, 7 );
    if( quest.getUI8AL() != 6 || !interact( 1450123, 3 ) || !interact( 1450125, 5 ) ||
        !interact( 2649988, 6 ) || quest.getSeq() != 2 || quest.getUI8BH() != 4 ||
        interact( 1145490, 8 ) || !interact( 1161162, 7 ) || quest.getSeq() != 255 ||
        !interact( 1145490, 8, 1 ) || !pPlayer->getEvent( 65661 ) )
      return false;
    events.handleReturnEventScene( *pPlayer, 65661, 88, 0, 1, { 0 } );
    Logger::info( "Gridania briefing, glimshroom, unique eggs and two-stage delivery passed" );
    return !pPlayer->getEventCount() && quest.getSeq() == 255;
  }
}// namespace Sapphire::World::Tests
