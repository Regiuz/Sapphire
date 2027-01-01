#pragma once

#include <Common.h>
#include "ForwardsZone.h"
#include "Event/EventHandler.h"
#include "Notifications/Forwards.h"

#include "Territory/Territory.h"

#include <bitset>
#include <map>

namespace Sapphire::World::Manager
{
  using QuestMap = std::unordered_map< uint32_t, std::shared_ptr< Excel::ExcelStruct< Excel::Quest > > >;
  using EObjDataCache = std::unordered_map< uint32_t, std::shared_ptr< Excel::ExcelStruct< Excel::EObj > > >;
  using ENpcDataCache = std::unordered_map< uint32_t, std::shared_ptr< Excel::ExcelStruct< Excel::ENpcBase > > >;

  class MapMgr
  {
  public:
    enum UpdateMode : uint8_t
    {
      Quest = 1,
      GuildLeveAssignment = 2,
      GuildOrderGuide = 4,
      TripleTriad = 8,
      CustomTalk = 16,
      PreHandler = 32,

      QuestCompletion = Quest | GuildLeveAssignment | TripleTriad | CustomTalk, // 3.3 BeginMapUpdate 0x1B
      Fates = 0x0F,

      All = 0x3F
    };

    explicit MapMgr( bool eagerENpcEObjCache = true ) : m_eagerENpcEObjCache( eagerENpcEObjCache )
    {
    }

    bool loadQuests();

    void updateAll( Entity::Player& player );
    void updateQuests( Entity::Player& player );
    void onActiveQuestChanged( const Notifications::ActiveQuestChanged& event );
    void onQuestCompletionUpdated( const Notifications::QuestCompletionUpdated& event );
    void onPlayerClassJobUpdated( const Notifications::PlayerClassJobUpdated& event );
    void onPlayerWarpFinished( const Notifications::PlayerWarpFinished& event );

    struct EventData
    {
      uint32_t iconId;
      uint32_t layoutId;
      uint32_t handlerId;
    };

    struct less
    {
      constexpr bool operator()( const EventData& _Left, const EventData& _Right ) const
      {
        const uint16_t left = _Left.handlerId;
        const uint16_t right = _Right.handlerId;

        if( left == right )
        {
          const uint16_t typeLeft = _Left.handlerId >> 16;
          const uint16_t typeRight = _Right.handlerId >> 16;

          return typeLeft < typeRight;
        }

        return left < right;
      }
    };

    using EventSet = std::multiset< EventData, less >;

    EventSet getMarkers( Entity::Player& player, UpdateMode mode );
    Event::EventHandler::QuestAvailability questOfferState( Entity::Player& player, uint32_t questId,
        uint32_t baseId, Excel::Quest& quest, std::string* reason = nullptr );
    bool canAcceptQuest( Entity::Player& player, uint32_t questId, Excel::Quest& quest );

  private:
    QuestMap m_questCacheMap;
    ENpcDataCache m_eNpcCacheMap;
    EObjDataCache m_eObjCacheMap;
    bool m_eagerENpcEObjCache;

    std::shared_ptr< Excel::ExcelStruct< Excel::Quest > > getQuestRow( uint32_t questId );
    std::shared_ptr< Excel::ExcelStruct< Excel::ENpcBase > > getENpcBaseRow( uint32_t eNpcBaseId );
    std::shared_ptr< Excel::ExcelStruct< Excel::EObj > > getEObjRow( uint32_t eObjBaseId );

    void insertQuest( Entity::Player& player, uint32_t questId, uint32_t layoutId, uint32_t baseId, EventSet& mapData );

    Event::EventHandler::QuestAvailability resolveQuestOffer( Entity::Player& player, uint32_t questId,
        uint32_t baseId, Excel::Quest& quest, std::string* reason, bool forMap );
    bool isQuestVisible( Entity::Player& player, uint32_t questId, Excel::Quest& quest,
                         bool ignoreGearSetsHeader = false );
    bool isQuestAvailable( Entity::Player& player, Excel::Quest& quest, std::string* reason = nullptr );
    bool isTripleTriadAvailable( Entity::Player& player, uint32_t tripleTriadId );

    void sendPackets( Entity::Player& player, const EventSet& mapData, UpdateMode updateMode );
  };

}
