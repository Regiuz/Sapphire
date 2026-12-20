#include <Common.h>
#include <Service.h>
#include "Quest/QuestRequirements.h"

#include <Exd/ExdData.h>

#include <Event/EventHandler.h>
#include <Event/Director.h>

#include <Network/CommonActorControl.h>
#include <Network/GameConnection.h>
#include <Network/PacketDef/Zone/ServerZoneDef.h>
#include <Network/PacketWrappers/ActorControlSelfPacket.h>

#include <Logging/Logger.h>
#include <unordered_set>
#include <Util/Util.h>

#include <Actor/Player.h>
#include <Inventory/Item.h>

#include "Territory/InstanceObjectCache.h"
#include "Script/ScriptMgr.h"
#include "Script/NativeScriptMgr.h"

#include "MapMgr.h"

#include "Session.h"
#include "WorldServer.h"
#include "DatCategories/InstanceObjectParser.h"

using namespace Sapphire::Event;
using namespace Sapphire::Network::Packets;
using namespace Sapphire::Network::Packets::WorldPackets::Server;
using namespace Sapphire::World::Manager;

bool MapMgr::loadQuests()
{
  const auto startMs = Common::Util::getTimeMs();
  m_questCacheMap.clear();
  m_eNpcCacheMap.clear();
  m_eObjCacheMap.clear();

  if( m_eagerENpcEObjCache )
  {
    auto& exdData = Common::Service< Data::ExdData >::ref();
    m_eNpcCacheMap = exdData.getRows< Excel::ENpcBase >();
    m_eObjCacheMap = exdData.getRows< Excel::EObj >();

    Logger::info( "MapMgr: Hybrid preload enabled - cached {} ENpcBase rows and {} EObj rows, quests lazy ({}ms)",
                  m_eNpcCacheMap.size(),
                  m_eObjCacheMap.size(),
                  Common::Util::getTimeMs() - startMs );
    return true;
  }

  Logger::info( "MapMgr: Deferred EXD preload enabled (quests/enpcs/eobjs cached on demand) in {}ms",
                Common::Util::getTimeMs() - startMs );

  return true;
}

std::shared_ptr< Excel::ExcelStruct< Excel::Quest > > MapMgr::getQuestRow( uint32_t questId )
{
  auto it = m_questCacheMap.find( questId );
  if( it != m_questCacheMap.end() )
    return it->second;

  auto& exdData = Common::Service< Data::ExdData >::ref();
  auto row = exdData.getRow< Excel::Quest >( questId );
  if( row )
    m_questCacheMap.emplace( questId, row );

  return row;
}

std::shared_ptr< Excel::ExcelStruct< Excel::ENpcBase > > MapMgr::getENpcBaseRow( uint32_t eNpcBaseId )
{
  auto it = m_eNpcCacheMap.find( eNpcBaseId );
  if( it != m_eNpcCacheMap.end() )
    return it->second;

  auto& exdData = Common::Service< Data::ExdData >::ref();
  auto row = exdData.getRow< Excel::ENpcBase >( eNpcBaseId );
  if( row )
    m_eNpcCacheMap.emplace( eNpcBaseId, row );

  return row;
}

std::shared_ptr< Excel::ExcelStruct< Excel::EObj > > MapMgr::getEObjRow( uint32_t eObjBaseId )
{
  auto it = m_eObjCacheMap.find( eObjBaseId );
  if( it != m_eObjCacheMap.end() )
    return it->second;

  auto& exdData = Common::Service< Data::ExdData >::ref();
  auto row = exdData.getRow< Excel::EObj >( eObjBaseId );
  if( row )
    m_eObjCacheMap.emplace( eObjBaseId, row );

  return row;
}

void MapMgr::onPlayerWarpFinished( const Notifications::PlayerWarpFinished& event )
{
  updateAll( event.player );
}

void MapMgr::updateAll( Entity::Player& player )
{
  sendPackets( player, getMarkers( player, All ), All );
}

void MapMgr::onActiveQuestChanged( const Notifications::ActiveQuestChanged& event )
{
  updateQuests( event.player );
}

void MapMgr::onQuestCompletionUpdated( const Notifications::QuestCompletionUpdated& event )
{
  updateQuests( event.player );
}

void MapMgr::onPlayerClassJobUpdated( const Notifications::PlayerClassJobUpdated& event )
{
  updateQuests( event.player );
}

void MapMgr::updateQuests( Entity::Player& player )
{
  sendPackets( player, getMarkers( player, Quest ), Quest );
}

MapMgr::EventSet MapMgr::getMarkers( Entity::Player& player, UpdateMode mode )
{
  auto& exdData = Common::Service< Data::ExdData >::ref();
  auto& objectCache = Common::Service< Sapphire::InstanceObjectCache >::ref();

  EventSet mapData;

  if( auto eventNpcs = objectCache.getAllENpc( player.getTerritoryTypeId() ) )
  {
    for( const auto& eventNpc : *eventNpcs )
    {
      auto eNpcRow = getENpcBaseRow( eventNpc.second->header.BaseId );
      if( !eNpcRow )
        continue;

      for( const auto& handler : eNpcRow->data().EventHandler )
      {
        const auto npcData = handler.EventHandler;

        if( npcData == 0 )
          continue; // Some npcs have data gaps, so we have to iterate through the entire array

        const auto eventHandlerType = static_cast< EventHandler::EventHandlerType >( npcData >> 16 );
        if( mode == Quest && eventHandlerType != EventHandler::EventHandlerType::Quest )
          continue;

        EventData eventData{ 0, eventNpc.first, npcData };
        switch( eventHandlerType )
        {
          case EventHandler::EventHandlerType::Quest:
            insertQuest( player, npcData, eventNpc.first, eventNpc.second->header.BaseId, mapData );
            break;
          case EventHandler::EventHandlerType::GuildLeveAssignment:
          {
            if( player.hasReward( static_cast< Common::UnlockEntry >( 5 ) ) )
            {
              auto guildLeve = exdData.getRow< Excel::GuildleveAssignment >( npcData )->data();

              eventData.iconId = exdData.getRow< Excel::EventIconType >( 5 )->data().MapAvailable + 1;

              if( player.isQuestCompleted( guildLeve.UnlockQuest ) ||
                  ( ( guildLeve.NeedGrandCompanyRank > 0 || npcData == 393217 || npcData == 393223 || npcData == 393225 ) && // Leve npc locations: Bentbranch / Horizon / Swiftperch
                  ( player.isQuestCompleted( 220 ) || player.isQuestCompleted( 687 ) || player.isQuestCompleted( 693 ) ) ) )
              {
                if( guildLeve.NeedGrandCompanyRank > 0 && player.getGc() != 0 )
                {
                  for( int8_t i = 0; i < 3; ++i )
                  {
                    if( player.getGcRankArray()[ i ] >= guildLeve.NeedGrandCompanyRank )
                    {
                      mapData.insert( eventData );
                      break;
                    }
                  }
                }
                else
                {
                  mapData.insert( eventData );
                }
              }
            }
            break;
          }
          case EventHandler::EventHandlerType::CustomTalk:
          {
            // Include only the beginner arena icon yet. There a few other ones, that aren't referenced in the game files (Some examples are: The Triple Triad Tournament npc which has multiple icons and the ocean fishing icon)
            if( npcData == 721223 )
            {
              auto customTalk = exdData.getRow< Excel::CustomTalk >( npcData )->data();

              eventData.iconId = customTalk.MapIcon;

              mapData.insert( eventData );
            }
            break;
          }
          case EventHandler::EventHandlerType::GuildOrderGuide:
          {
            if( player.hasReward( static_cast< Common::UnlockEntry>( 7 ) ) )
            {
              eventData.iconId = exdData.getRow< Excel::EventIconType >( 6 )->data().MapAvailable + 1;

              mapData.insert( eventData );
            }
            break;
          }
          case EventHandler::EventHandlerType::TripleTriad:
          {
            if( npcData == 2293771 ) // Triple Triad Master npc for now only
            {
              eventData.iconId = exdData.getRow< Excel::EventIconType >( 7 )->data().MapAvailable + 1;

              mapData.insert( eventData );
            }
            break;
          }
          default:
            break;
        }
      }
    }
  }

  if( auto eventObjs = objectCache.getAllEObj( player.getTerritoryTypeId() ) )
  {
    for( const auto& eventObj : *eventObjs )
    {
      auto eObjRow = getEObjRow( eventObj.second->header.BaseId );
      if( !eObjRow )
        continue;

      const auto handlerId = eObjRow->data().EventHandler;
      if( handlerId >> 16 == EventHandler::EventHandlerType::Quest )
        insertQuest( player, handlerId, eventObj.first, eventObj.second->header.BaseId, mapData );
    }
  }

  return mapData;
}

namespace
{
  // The 3.3 HideOfferIcon column is set on all ten job introductions,
  // Sylph-management and most class steps. Allow their prerequisite graph
  // to use the normal visibility and availability checks on the map.
  bool onJobRoute( uint32_t questId )
  {
    static const auto route = [] {
      auto& exd = Sapphire::Common::Service< Sapphire::Data::ExdData >::ref();
      std::unordered_set< uint32_t > ids;
      // Include the other level 30 Ninja quest and existing ARR mage follow-ups.
      std::vector< uint32_t > pending{ 65749, 66585, 66591, 66597, 66603, 66614, 66620, 66621, 66627, 66633 };
      while( !pending.empty() )
      {
        const auto id = pending.back();
        pending.pop_back();
        if( !id || !ids.insert( id ).second )
          continue;
        if( auto row = exd.getRow< Excel::Quest >( id ) )
          for( auto previous : row->data().PrevQuest )
            pending.push_back( previous );
      }
      return ids;
    }();
    return route.count( questId ) != 0;
  }
}

void MapMgr::insertQuest( Entity::Player& player, uint32_t questId, uint32_t layoutId, uint32_t baseId, EventSet& mapData )
{
  auto& exdData = Common::Service< Data::ExdData >::ref();
  auto& scriptMgr = Common::Service< Scripting::ScriptMgr >::ref();

  auto questRow = getQuestRow( questId );
  if( !questRow )
    return;

  auto& quest = questRow->data();

  if( quest.Client == baseId && ( !quest.HideOfferIcon || onJobRoute( questId ) ) && isQuestVisible( player, questId, quest ) )
  {
    auto script = scriptMgr.getNativeScriptHandler().getScript< Sapphire::ScriptAPI::QuestScript >( questId );

    // Just don't show quests on map, that aren't implemented yet
    if( !script )
      return;

    EventData eventData;
    eventData.handlerId = questId;
    eventData.layoutId = layoutId;

    auto eventState = script->getQuestAvailability( player, questId );

    if( eventState == Event::EventHandler::QuestAvailability::Available || eventState == Event::EventHandler::QuestAvailability::Locked )
    {
      if( eventState == Event::EventHandler::QuestAvailability::Available && isQuestAvailable( player, questId, quest ) )
        eventData.iconId = exdData.getRow< Excel::EventIconType >( quest.IconType )->data().MapAvailable + 1 + quest.Repeatable;
      else
        eventData.iconId = exdData.getRow< Excel::EventIconType >( quest.IconType )->data().MapInvalid + 1 + quest.Repeatable;

      mapData.insert( eventData );
    }
  }
}

bool MapMgr::canAcceptQuest( Entity::Player& player, uint32_t questId, Excel::Quest& quest )
{
  return isQuestVisible( player, questId, quest ) && isQuestAvailable( player, questId, quest );
}

bool MapMgr::isQuestAvailable( Entity::Player& player, uint32_t questId, Excel::Quest& quest )
{
  if( quest.GrandCompany && quest.GrandCompany != player.getGc() )
    return false;
  if( quest.GrandCompanyRank )
  {
    const auto company = player.getGc();
    const auto& ranks = player.getGcRankArray();
    if( !company || company > ranks.size() || ranks[ company - 1 ] < quest.GrandCompanyRank )
      return false;
  }

  if( !QuestRequirements::matches( quest.InstanceContent, quest.InstanceContentOperator, [ & ]( uint32_t id ) {
        return player.getDutyProgress().isCleared( id );
      } ) )
    return false;

  if( quest.TimeBegin || quest.TimeEnd )
  {
    uint64_t curEorzeaTime = Sapphire::Common::Util::getEorzeanTimeStamp();
    uint32_t convTime = 100 * ( curEorzeaTime / 3600 % 24 ) + curEorzeaTime / 60 % 60;

    if( quest.TimeBegin <= quest.TimeEnd )
    {
      if( convTime < quest.TimeBegin || convTime >= quest.TimeEnd )
        return false;
    }
    else
    {
      if( convTime < quest.TimeBegin && convTime >= quest.TimeEnd )
        return false;
    }
  }

  return QuestRequirements::meetsClassLevel( quest, player );
}

bool MapMgr::isQuestVisible( Entity::Player& player, uint32_t questId, Excel::Quest& quest )
{
  auto& exdData = Common::Service< Data::ExdData >::ref();

  if( ( player.isQuestCompleted( questId ) && ( !quest.Repeatable && questId != 67114 ) ) || player.hasQuest( questId ) )
    return false;

  if( quest.ClassJobUnlock )
  {
    // ClassJobUnlock is a ClassJob row ID. WorkIndex is a shared EXP
    // slot and differs even for starting classes such as Pugilist.
    const auto required = static_cast< Common::ClassJob >( quest.ClassJobUnlock );
    if( quest.ClassJobUnlockFlag == 3 )
    {
      auto first = player.getFirstClass();
      if( ( static_cast< uint8_t >( first ) ? first : player.getClass() ) != required )
        return false;
    }
    else if( quest.ClassJobUnlockFlag == 4 )
    {
      if( player.getFirstClass() == required || player.isClassJobUnlocked( required ) )
        return false;
    }
    else
    {
      return false;
    }
  }

  // Was this really ever used?
  if( quest.StartTown && quest.StartTown != player.getStartTown() )
    return false;

  if( Common::CURRENT_EXPANSION_ID < quest.Expansion )
    return false;

  if( quest.Mount && !player.hasMount( quest.Mount ) )
    return false;

  if( quest.GrandCompany && quest.GrandCompany != player.getGc() )
    return false;

  if( quest.Header != 0 && !player.hasReward( static_cast< Common::UnlockEntry >( quest.Header ) ) )
    return false;

  if( !QuestRequirements::matches( quest.PrevQuest, quest.PrevQuestOperator, [ & ]( uint32_t id ) {
        return player.isQuestCompleted( id );
      } ) )
    return false;

  if( QuestRequirements::matches( quest.ExcludeQuest, quest.ExcludeQuestOperator, [ & ]( uint32_t id ) {
        return player.isQuestCompleted( id ) || player.hasQuest( id );
      }, false ) )
    return false;

  if( quest.Festival )
  {
    auto& territoryMgr = Common::Service< Manager::TerritoryMgr >::ref();
    auto& festival = territoryMgr.getCurrentFestival();

    if( quest.Festival != festival.first && quest.Festival != festival.second )
      return false;

    // Don't show festivals with begin state other than 0 yet
    if( quest.FestivalPhaseBegin != 0 )
      return false;
  }

  if( ( quest.Type & 1 ) == 0 )
  {
    auto classJobCategory = exdData.getRow< Excel::ClassJobCategory >( quest.ClassJob );

    if( !classJobCategory )
      return false;

    for( auto i = 1; i <= Common::CLASSJOB_TOTAL; ++i )
    {
      if( i == Common::CLASSJOB_TOTAL )
        return false;

      if( classJobCategory->data().ClassJob[ i ] )
      {
        if( player.getLevelForClass( static_cast< Common::ClassJob >( i ) ) >=  quest.ClassLevel )
          break;
      }
    }
  }
  else
  {
    if( player.getLevel() < quest.ClassLevel )
      return false;
  }

  if( quest.BeastTribe )
    return false;

  if( quest.House )
    return false;

  if( quest.DeliveryQuest )
    return false;

  return true;
}

bool MapMgr::isTripleTriadAvailable( Entity::Player& player, uint32_t tripleTriadId )
{
  // TODO: map out Triple Triad sheet
  /*auto& exdData = Common::Service< Data::ExdData >::ref();
  auto tripleTriad = exdData.getRow< Excel::TripleTriad >( tripleTriadId );

  if( tripleTriad->previousQuestJoin == 1 )
  {
    for( int32_t i = 0; i < 3; i++ )
    {
      if( tripleTriad->previousQuest[ i ] == 0 )
        continue;

      if( !player.isQuestCompleted( tripleTriad->previousQuest[ i ] ) )
        return false;
    }
  }
  else if( tripleTriad->previousQuestJoin == 2 )
  {
    for( int32_t i = 0; i < 3; i++ )
    {
      if( tripleTriad->previousQuest[ i ] == 0 )
        continue;

      if( player.isQuestCompleted( tripleTriad->previousQuest[ i ] ) )
        break;

      if( i == 2 )
        return false;
    }
  }*/

  return true;
}

void MapMgr::sendPackets( Entity::Player& player, const EventSet& mapData, UpdateMode updateMode )
{
  auto& server = Common::Service< World::WorldServer >::ref();
  server.queueForPlayer( player.getCharacterId(), makeActorControlSelf( player.getId(), Network::ActorControl::BeginMapUpdate, updateMode ) );

  auto it = mapData.begin();
  auto remaining = mapData.size();
  auto send = [ & ]( auto pPacket ) {
    auto& data = pPacket->data();
    const auto count = std::min( remaining, std::size( data.iconIds ) );
    data.numOfMarkers = static_cast< uint8_t >( count );
    for( size_t i = 0; i < count; ++i, ++it )
    {
      data.iconIds[ i ] = it->iconId;
      data.layoutIds[ i ] = it->layoutId;
      data.handlerIds[ i ] = it->handlerId;
    }

    remaining -= count;
    server.queueForPlayer( player.getCharacterId(), pPacket );
  };

  // Keep the entire batch between one pair of controls, including an empty refresh.
  do
  {
    if( remaining <= 2 )
      send( makeZonePacket< FFXIVIpcMapMarker2 >( player.getId() ) );
    else if( remaining <= 4 )
      send( makeZonePacket< FFXIVIpcMapMarker4 >( player.getId() ) );
    else if( remaining <= 8 )
      send( makeZonePacket< FFXIVIpcMapMarker8 >( player.getId() ) );
    else if( remaining <= 16 )
      send( makeZonePacket< FFXIVIpcMapMarker16 >( player.getId() ) );
    else if( remaining <= 32 )
      send( makeZonePacket< FFXIVIpcMapMarker32 >( player.getId() ) );
    else if( remaining <= 64 )
      send( makeZonePacket< FFXIVIpcMapMarker64 >( player.getId() ) );
    else
      send( makeZonePacket< FFXIVIpcMapMarker128 >( player.getId() ) );
  } while( remaining );

  server.queueForPlayer( player.getCharacterId(), makeActorControlSelf( player.getId(), Network::ActorControl::FinishMapUpdate ) );
}
