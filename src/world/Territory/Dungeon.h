#pragma once

#include <Common.h>
#include "ForwardsZone.h"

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
      bool awarded{ false };
    };

    void beginStep();
    void finishStep();
    void awardTreasure();

    InstanceContent& m_instance;
    std::vector< Step > m_steps;
    std::vector< Treasure > m_treasure;
    std::set< std::string > m_used;
    std::optional< Common::Vector3 > m_checkpoint;
    size_t m_step{ 0 };
    struct Drop {
      uint32_t item;
      int playerRoll{ 0 };
      int companionRoll{ 0 };
      std::weak_ptr< Entity::Player > winner;
    };
    std::deque< Drop > m_drops;
  };
}// namespace Sapphire::World
