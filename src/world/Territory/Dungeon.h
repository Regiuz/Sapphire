#pragma once

#include <Common.h>
#include "ForwardsZone.h"
#include <Network/PacketDef/Zone/Loot.h>

#include <deque>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <vector>

namespace Sapphire::World
{
  class Dungeon
  {
  public:
    explicit Dungeon( InstanceContent& instance );
    void load( const std::string& name );
    void meetPathfinder( Entity::Player& player );
    void update( uint64_t tickCount );
    void interact( Entity::Player& player, Entity::EventObject& object );
    std::string startBossTest( Entity::Player& player, const std::string& choice );
    bool isCurrentObjective( const std::string& name ) const;
    using Coffer = Network::Packets::WorldPackets::Server::FFXIVIpcCreateTreasure;
    std::vector< Coffer > getCoffers( const Entity::Player& player ) const;
    void sendCoffers( Entity::Player& player, uint32_t treasureId = 0 ) const;
    bool openTreasure( Entity::Player& player, uint32_t treasureId );
    void updateLoot( uint64_t tickCount );
    using LootRight = Network::Packets::WorldPackets::Server::FFXIVIpcLootRight;
    std::vector< LootRight > getLootRights( Entity::Player& player ) const;
    void sendLootRights( Entity::Player& player, uint32_t treasureId = 0 ) const;
    std::string selectLoot( Entity::Player& player, uint32_t treasureId, uint32_t slot, uint8_t action );
    std::string vote( Entity::Player& player, const std::string& choice );
    const std::optional< Common::Vector3 >& getCheckpoint() const;
    const std::optional< Common::Vector3 >& partyDestination() const { return m_partyDestination; }
    void applyDoom( Entity::CharaPtr source, Entity::CharaPtr target );
    Entity::EventObjectPtr nearestLamp( const Common::Vector3& from ) const;
    bool extinguishLamp( Entity::Player& player, Entity::EventObject& lamp );
    struct Pool {
      Entity::AreaObjectPtr actor;
      uint64_t expires;
    };
    const std::deque< Pool >& toxicPools() const { return m_toxicPools; }

  private:
    struct Lift {
      struct Landing {
        Entity::EventObjectPtr gate, call, lever;
        Common::Vector3 center;
      };
      Landing floors[ 2 ];
      Entity::EventObjectPtr platform;
      size_t step;
      unsigned floor{ 0 };
      uint64_t arrival{ 0 };
      std::vector< std::weak_ptr< Entity::Player > > riders;
      std::weak_ptr< Entity::Player > boardedAtLanding;
    };
    std::vector< Lift > m_lifts;
    void setLiftControls( Lift& lift );
    bool useLift( Entity::Player& player, Entity::EventObject& object );
    void updateLifts( uint64_t now );

    struct Step {
      std::vector< std::string > encounters;
      std::vector< std::string > objects;
      std::vector< std::string > open;
      std::vector< std::string > optional;
      std::string skipIf;
      std::optional< Common::Vector3 > destination;
      std::optional< Common::Vector3 > checkpoint;
      std::optional< uint8_t > sequence;
    };

    struct Treasure {
      std::string encounter;
      std::string objective;
      std::string table;
      uint32_t directItem{ 0 };
      uint64_t createdAt{ 0 };
      uint32_t layoutId;
      uint32_t baseId;
      Common::Vector3 position;
      float rotation;
      uint32_t id{ 0 };
      bool opened{ false };
    };

    void beginStep();
    void finishStep();
    void initObjectives();
    bool interactObjective( Entity::Player& player, Entity::EventObject& object );
    void updateObjectives( const std::string& key, uint64_t now );
    void updateQarn( const std::string& key, uint64_t now );
    void updateGyges( uint64_t now );
    struct Breach {
      uint32_t bossId{ 0 };
      unsigned hits{ 0 };
      unsigned servants{ 0 };
      uint64_t nextServant{ 0 };
      std::map< uint32_t, uint64_t > nextStrike;
    } m_breach;
    void updateBattrap( uint64_t now );
    void updateGraffias( uint64_t now );
    void updateAmandine( uint64_t now );
    void updateAiatar( uint64_t now );
    void updateBrayflox( const std::string& key, uint64_t now );
    void updatePathfinders();
    struct Rescue
    {
      Entity::BNpcPtr pathfinder;
      std::vector< Entity::BNpcPtr > attackers;
      bool warned{ false };
    };
    std::map< uint32_t, Rescue > m_rescues;
    uint64_t m_nextWhistle{ 0 };
    uint64_t m_nextBangToss{ 0 };
    uint64_t m_bangTossEnd{ 0 };
    uint8_t m_lampPhase{ 0 };
    uint64_t m_lampPulse{ 0 };
    Action::ActionPtr m_vomit;
    std::deque< Pool > m_toxicPools;
    uint64_t m_toxicPulse{ 0 };
    void updateRedbellies( uint64_t now );
    void updateGoblinBombs( const std::string& key, uint64_t now );
    void updateBubbles( uint64_t now );
    void updateBlueFlames();
    void updateCamio( uint64_t now );
    void updateGiants();
    uint64_t m_camioRaise{ 0 };
    std::map< uint32_t, uint64_t > m_bubbleTimers;
    std::set< uint32_t > m_fallenHounds;
    uint32_t m_busoId{ 0 };
    void openGate( const std::string& name );
    void updateDoom( uint64_t now );
    void unlockTreasure();
    void fadeTreasure( uint32_t treasureId );
    void finishLoot( uint32_t treasureId, uint8_t slot, uint32_t winnerId, uint8_t roll = 0 );
    using LootAction = Network::Packets::WorldPackets::Client::LootAction;
    std::string resolveLoot( Entity::Player& player, uint32_t treasureId, uint32_t slot, std::optional< LootAction > choice );
    bool canRoll( const Entity::Player& player ) const;
    void sendLootResult( uint32_t treasureId, uint8_t slot, uint32_t winnerId, uint8_t roll ) const;

    InstanceContent& m_instance;
    bool m_visibleObjectives{ false };
    bool m_scriptedDirector{ false };
    std::vector< Step > m_steps;
    std::vector< Treasure > m_treasure;
    std::set< std::string > m_used;
    std::map< std::string, uint64_t > m_terminalSince;
    void updateTerminals( uint64_t now );
    std::set< std::string > m_optional;
    std::set< std::string > m_completed;
    std::optional< Common::Vector3 > m_partyDestination;
    Entity::AreaObjectPtr m_poisonPool;
    Action::ActionPtr m_stickyWeb;
    Action::ActionPtr m_deadlyThrust;
    std::vector< Entity::BNpcPtr > m_bossPods;
    uint32_t m_graffiasId{ 0 };
    uint64_t m_nextPool{ 0 };
    uint64_t m_nextChanterCast{ 0 };
    uint64_t m_nextBombVolley{ 0 };
    bool m_largeBombThrown{ false };
    std::vector< std::weak_ptr< Entity::Chara > > m_doomed;
    uint64_t m_doomDeadline{ 0 };
    size_t m_tile{ 0 };
    std::optional< Common::Vector3 > m_checkpoint;
    size_t m_step{ 0 };
    struct Drop {
      uint32_t treasureId;
      uint8_t slot;
      uint32_t item;
      uint32_t order;
      uint64_t expiresAt;
      std::weak_ptr< Entity::Player > owner;
      int playerRoll{ 0 };
      int companionRoll{ 0 };
      std::weak_ptr< Entity::Player > winner;
    };
    uint64_t m_tickCount{ 0 };
    uint32_t m_nextOrder{ 0 };
    std::deque< Drop > m_drops;
  };
}// namespace Sapphire::World
