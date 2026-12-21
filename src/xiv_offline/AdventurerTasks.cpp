#include "AdventurerTasks.h"

#include <Event/EventHandler.h>
#include <Exd/ExdData.h>
#include <Quest/QuestRequirements.h>
#include <Service.h>
#include <Territory/InstanceObjectCache.h>
#include <datReader/DatCategories/bg/lgb.h>

#include <algorithm>
#include <fstream>
#include <Logging/Logger.h>
#include <nlohmann/json.hpp>
#include <map>
#include <set>

namespace Sapphire::World::AdventurerTasks
{
  uint32_t advanceStory( size_t profile, uint8_t level, const VisitorRules& rules, std::set< uint32_t >& completed )
  {
    // Abstract one off-screen chapter at a time. Follow the actual ARR prerequisite
    // graph back from The Ultimate Weapon. Never invoke a player's quest scripts.
    if( !rules.quests )
      return 0;
    auto& exd = Common::Service< Data::ExdData >::ref();
    std::set< uint32_t > visiting;
    const auto done = [ & ]( uint32_t id ) { return completed.count( id ) != 0; };
    auto next = [ & ]( auto&& self, uint32_t id ) -> uint32_t {
      if( !id || done( id ) || !visiting.insert( id ).second )
        return 0;
      auto row = exd.getRow< Excel::Quest >( id );
      if( !row )
        return 0;
      const auto& q = row->data();
      if( q.Expansion || q.Festival || q.Repeatable ||
          QuestRequirements::matches( q.ExcludeQuest, q.ExcludeQuestOperator, done, false ) )
        return 0;
      if( !QuestRequirements::matches( q.PrevQuest, q.PrevQuestOperator, done ) )
      {
        // Keep each traveller on a consistent starting-city and company branch.
        const auto count = std::size( q.PrevQuest );
        for( size_t i = 0; i < count; ++i )
        {
          const auto prior = q.PrevQuest[ ( profile + i ) % count ];
          if( !prior || done( prior ) )
            continue;
          if( auto step = self( self, prior ) )
            return step;
          if( q.PrevQuestOperator == 2 )
            break;
        }
        return 0;
      }
      if( q.ClassLevel > level || ( q.InstanceContent[ 0 ] && ( !rules.duties || !rules.combat ) ) )
        return 0;
      if( !rules.combat )
        for( const auto& event : q.EventListener )
          if( event.Event == Event::EventHandler::BattleReward )
            return 0;
      return id;
    };
    const auto step = next( next, 66060 );
    if( step )
      completed.insert( step );
    return step;
  }

  bool Area::canAccept( uint32_t questId, const Entity::Player& player, const std::set< uint32_t >& completed ) const
  {
    if( completed.count( questId ) )
      return false;

    auto pQuest = Common::Service< Data::ExdData >::ref().getRow< Excel::Quest >( questId );
    if( !pQuest || !QuestRequirements::meetsClassLevel( pQuest->data(), player ) )
      return false;

    const auto& quest = pQuest->data();
    if( QuestRequirements::matches( quest.ExcludeQuest, quest.ExcludeQuestOperator,
                                    [ & ]( uint32_t id ) { return completed.count( id ) != 0; }, false ) )
      return false;

    // Visitors arrive with an off-screen history. Enforce every prerequisite they
    // can actually perform here, without fabricating completions in their journal.
    return QuestRequirements::matches( quest.PrevQuest, quest.PrevQuestOperator, [ & ]( uint32_t id ) {
      return completed.count( id ) || std::none_of( quests.begin(), quests.end(), [ id ]( const auto& route ) {
        return route.questId == id;
      } );
    } );
  }

  // Use the client's local talk and hunt objectives. Visitors keep their own journal
  // and never start player scenes, instantiate private monsters or run duty scripts.
  Area load( uint16_t territoryType, const VisitorRules& rules )
  {
    Area area;
    auto& cache = Common::Service< InstanceObjectCache >::ref();
    auto& exd = Common::Service< Data::ExdData >::ref();
    // Meet at the overworld objective. Duty-clear markers are inside the instance.
    static const auto meetings = [] {
      std::map< uint32_t, uint16_t > result;
      std::ifstream input( "data/xiv_offline/dutyMeetings.json" );
      if( input )
      {
        try
        {
          const auto entries = nlohmann::json::parse( input );
          for( const auto& entry : entries )
            result.emplace( entry.at( "marker" ).get< uint32_t >(), entry.at( "level" ).get< uint16_t >() );
        } catch( const nlohmann::json::exception& e )
        {
          Logger::error( "Cannot load duty meeting points: {}", e.what() );
          result.clear();
        }
      }
      return result;
    }();
    if( rules.duties )
    {
      for( const auto& [ marker, level ] : meetings )
      {
        auto pMarker = exd.getRow< Excel::Level >( marker );
        if( pMarker && pMarker->data().TerritoryType == territoryType )
        {
          const auto& point = pMarker->data();
          area.duties.push_back( { 0, level, { { Activity::Duty, { point.TransX, point.TransY, point.TransZ } } } } );
        }
      }
    }

    for( const auto& [ id, crystal ] : exd.getRows< Excel::Aetheryte >() )
    {
      if( crystal->data().TerritoryType != territoryType )
        continue;
      for( auto range : crystal->data().PopRange )
      {
        auto arrival = range ? cache.getPopRangeInfo( range ) : nullptr;
        if( !arrival || ( arrival->m_territoryTypeId && arrival->m_territoryTypeId != territoryType ) )
          continue;
        area.stops.push_back( { Activity::Plaza, arrival->m_pos } );
        break;
      }
    }
    if( auto objects = cache.getAllEObj( territoryType ) )
    {
      for( const auto& [ id, object ] : *objects )
      {
        // Market boards and summoning bells from the 3.3 EObj sheet.
        switch( object->header.BaseId )
        {
          case 2000072: case 2000073: case 2000401: case 2000402: case 2000403:
          case 2000439: case 2000440: case 2000441: case 2000442: case 2000661:
          {
            const auto& p = object->header.Transformation.Translation;
            area.stops.push_back( { Activity::Market, { p.x, p.y, p.z } } );
            break;
          }
        }
      }
    }
    static const auto nodes = [] {
      std::map< uint16_t, std::vector< Common::Vector3 > > points;
      std::ifstream input( "data/xiv_offline/gathering.json" );
      if( input )
      {
        try
        {
          for( const auto& row : nlohmann::json::parse( input ) )
          {
            const auto& pos = row.at( "position" );
            points[ row.at( "territory" ).get< uint16_t >() ].push_back( { pos.at( 0 ), pos.at( 1 ), pos.at( 2 ) } );
          }
        } catch( const nlohmann::json::exception& e )
        {
          Logger::warn( "Skipping invalid visitor gathering locations: {}", e.what() );
        }
      }
      return points;
    }();
    if( auto it = nodes.find( territoryType ); it != nodes.end() )
      for( const auto& point : it->second )
        area.stops.push_back( { Activity::Gather, point } );

    auto pNpcs = cache.getAllENpc( territoryType );
    if( !pNpcs )
      return area;

    std::map< uint32_t, Common::Vector3 > locations;
    std::set< uint32_t > offers;
    for( const auto& [ id, pNpc ] : *pNpcs )
    {
      const auto base = pNpc->header.BaseId;
      auto pData = exd.getRow< Excel::ENpcBase >( base );
      if( !pData )
        continue;

      const auto& pos = pNpc->header.Transformation.Translation;
      const Common::Vector3 point{ pos.x, pos.y, pos.z };
      locations.emplace( base, point );
      bool merchant = false;
      for( const auto& handler : pData->data().EventHandler )
      {
        const auto event = handler.EventHandler;
        using Type = Event::EventHandler::EventHandlerType;
        if( rules.quests && ( event >> 16 ) == Type::Quest )
          offers.insert( event );
        else if( ( event >> 16 ) == Type::Shop )
          merchant = true;
      }
      area.stops.push_back( { merchant ? Activity::Shop : Activity::Visit, point } );
    }

    for( auto id : offers )
    {
      auto pQuest = exd.getRow< Excel::Quest >( id );
      if( !pQuest )
        continue;
      const auto& quest = pQuest->data();
      if( !locations.count( quest.Client ) || !locations.count( quest.Finish ) || quest.InstanceContent[ 0 ] || quest.Festival )
        continue;

      Assignment route{ id, quest.ClassLevel };
      route.steps.push_back( { Activity::Accept, locations.at( quest.Client ) } );
      bool supported = true;
      for( const auto& listener : quest.EventListener )
      {
        if( !listener.Sequence || listener.Sequence == 255 || !listener.Listener )
          continue;

        if( listener.Event == Event::EventHandler::Talk && locations.count( listener.Listener ) )
          route.steps.push_back( { Activity::Visit, locations.at( listener.Listener ) } );
        else if( listener.Event == Event::EventHandler::Talk && listener.Todo < std::size( quest.QuestTodo ) )
        {
          // Several pickups can share one object base. Use the individual map markers
          // rather than sending the visitor to the first instance repeatedly.
          const auto& todo = quest.QuestTodo[ listener.Todo ];
          uint8_t found = 0;
          for( const auto marker : todo.Marker )
          {
            if( !marker || found >= todo.CountableNum )
              break;
            auto pObject = cache.getEObj( marker );
            auto pLevel = exd.getRow< Excel::Level >( marker );
            if( !pObject || !pLevel || pLevel->data().TerritoryType != territoryType || pObject->header.BaseId != listener.Listener )
              continue;
            const auto& pos = pObject->header.Transformation.Translation;
            route.steps.push_back( { Activity::Inspect, { pos.x, pos.y, pos.z } } );
            ++found;
          }
          if( !found || found != todo.CountableNum )
          {
            supported = false;
            break;
          }
        }
        else if( rules.combat && listener.Event == Event::EventHandler::BattleReward &&
                 listener.Todo < std::size( quest.QuestTodo ) )
        {
          const auto& todo = quest.QuestTodo[ listener.Todo ];
          auto pMarker = exd.getRow< Excel::Level >( todo.Marker[ 0 ] );
          if( !pMarker || pMarker->data().TerritoryType != territoryType || !todo.CountableNum )
          {
            supported = false;
            break;
          }
          const auto& marker = pMarker->data();
          route.steps.push_back( { Activity::Hunt, { marker.TransX, marker.TransY, marker.TransZ }, listener.Listener, todo.CountableNum } );
        }
        else
        {
          supported = false;
          break;
        }
      }
      if( !supported || ( route.steps.size() == 1 && quest.Client == quest.Finish ) )
        continue;
      route.steps.push_back( { Activity::Report, locations.at( quest.Finish ) } );
      area.quests.push_back( std::move( route ) );
    }
    return area;
  }
}// namespace Sapphire::World::AdventurerTasks
