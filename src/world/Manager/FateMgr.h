#pragma once

#include <cstdint>
#include <deque>
#include <map>
#include <optional>
#include <set>
#include <vector>
#include <Encounter/Encounter.h>

namespace Sapphire::World::Manager
{
  class FateMgr
  {
  public:
    explicit FateMgr( Sapphire::Territory& territory );

    void update( uint64_t time );
    void clearPlayer( Entity::Player& player );
    void leave( Entity::Player& player );
    void onDeath( Entity::BNpc& npc );
    void interact( Entity::Player& player );
    void onTalk( Entity::Player& player, uint32_t actorId );
    void onYield( Entity::Player& player, uint16_t scene, uint8_t resumeId, uint8_t count, const std::vector< uint32_t >& results );
    void handleCommand( Entity::Player& player, uint16_t command, uint32_t id, uint32_t value );
    static bool smokeTest( Sapphire::Territory& territory );

  private:
    struct Collection
    {
      uint32_t item;
      uint32_t object;
      uint32_t graceSeconds;
      uint32_t intro;
      uint32_t request;
      uint32_t empty;
      uint32_t extra;
      uint32_t complete;
      std::map< uint32_t, Common::Vector3 > positions;

      struct Inventory
      {
        uint8_t count{ 0 };
        std::deque< uint32_t > recent;
      };

      std::map< uint32_t, Inventory > inventory;
      std::map< uint32_t, Entity::EventObjectPtr > objects;
      uint64_t deadline{ 0 };
    };

    struct Fate
    {
      Encounter::EncounterDefinition definition;
      Encounter::EncounterPtr pEncounter;
      uint32_t goal;
      uint32_t duration;
      uint32_t cooldown;
      uint32_t exp;
      uint32_t gil;
      uint32_t seals;
      uint8_t syncLevel;
      uint32_t bossLayout{ 0 };
      uint32_t protectLayout{ 0 };
      uint32_t startLayout{ 0 };
      bool enabled{ true };
      bool failed{ false };
      uint64_t nextStart{ 0 };
      uint64_t started{ 0 };
      uint64_t startEpoch{ 0 };
      uint64_t finished{ 0 };
      uint32_t completed{ 0 };
      std::optional< Collection > collection;
      uint8_t progress{ 0 };
      Common::FateStatus status{ Common::FateStatus::Inactive };
      std::map< uint32_t, uint32_t > credit;
      std::set< uint32_t > synced;
      std::set< uint32_t > announced;
      std::set< uint32_t > initialized;
    };

    Sapphire::Territory& m_territory;
    std::map< uint16_t, Fate > m_fates;
    std::set< uint32_t > m_directorPlayers;
    uint64_t m_nextRoll{ 0 };
    uint64_t m_nextUpdate{ 0 };
    bool eligible( const Fate& fate, uint64_t time ) const;
    void activate( Fate& fate, uint64_t time );
    void start( Fate& fate, uint64_t time );
    void finish( Fate& fate, uint64_t time, bool success );
    void remove( Fate& fate );
    static void removeContext( Fate& fate, Entity::Player& player );
    void updatePlayer( Fate& fate, Entity::Player& player );
    void setParticipation( Entity::Player& player, uint16_t id, uint8_t syncLevel );
    void sendContext( const Fate& fate, Entity::Player& player ) const;
    void clearCollection( Fate& fate );
    void collect( Entity::Player& player, uint32_t actorId );
    void deliver( Fate& fate, Entity::Player& player, uint32_t quantity );
    static void sendInventory( const Fate& fate, Entity::Player& player );
    static bool receiveItem( Fate& fate, Entity::Player& player );
    static bool inRange( const Fate& fate, const Entity::Player& player );
    static void reward( const Fate& fate, Entity::Player& player, uint32_t credit );
  };
}// namespace Sapphire::World::Manager
