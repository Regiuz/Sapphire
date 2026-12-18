#pragma once

#include <Common.h>
#include "ForwardsZone.h"
#include <Network/PacketDef/Zone/Loot.h>

#include <deque>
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
    void update( uint64_t tickCount );
    void interact( Entity::Player& player, Entity::EventObject& object );
    using Coffer = Network::Packets::WorldPackets::Server::FFXIVIpcCreateTreasure;
    std::vector< Coffer > getCoffers( const Entity::Player& player ) const;
    void sendCoffers( Entity::Player& player, uint32_t treasureId = 0 ) const;
    bool openTreasure( Entity::Player& player, uint32_t treasureId );
    void updateLoot( uint64_t tickCount );
    using LootRight = Network::Packets::WorldPackets::Server::FFXIVIpcLootRight;
    std::vector< LootRight > getLootRights( Entity::Player& player ) const;
    void sendLootRights( Entity::Player& player ) const;
    std::string selectLoot( Entity::Player& player, uint32_t treasureId, uint32_t slot, uint8_t action );
    std::string vote( Entity::Player& player, const std::string& choice );
    const std::optional< Common::Vector3 >& getCheckpoint() const;

  private:
    struct Step {
      std::vector< std::string > encounters;
      std::vector< std::string > objects;
      std::vector< std::string > open;
      std::optional< Common::Vector3 > destination;
      std::optional< Common::Vector3 > checkpoint;
      std::optional< uint8_t > sequence;
    };

    struct Treasure {
      std::string encounter;
      std::string table;
      uint32_t layoutId;
      uint32_t baseId;
      Common::Vector3 position;
      float rotation;
      uint32_t id{ 0 };
      bool opened{ false };
    };

    void beginStep();
    void finishStep();
    void unlockTreasure();
    void fadeTreasure( uint32_t treasureId );
    void finishLoot( uint32_t treasureId, uint8_t slot, uint32_t winnerId );
    using LootAction = Network::Packets::WorldPackets::Client::LootAction;
    std::string resolveLoot( Entity::Player& player, uint32_t treasureId, uint32_t slot, std::optional< LootAction > choice );
    bool canRoll( const Entity::Player& player ) const;
    void sendLootResult( uint32_t treasureId, uint8_t slot, uint32_t winnerId ) const;

    InstanceContent& m_instance;
    bool m_visibleObjectives{ false };
    bool m_scriptedDirector{ false };
    std::vector< Step > m_steps;
    std::vector< Treasure > m_treasure;
    std::set< std::string > m_used;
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
