#pragma once

#include <ForwardsZone.h>
#include <array>
#include <cstdint>
#include <vector>

namespace Sapphire::World
{
  class Quest;

  class DutyProgress
  {
  public:
    using Flags = std::array< uint8_t, 66 >;

    const Flags& unlocks() const;
    const Flags& clears() const;
    bool isUnlocked( uint32_t contentId ) const;
    bool isCleared( uint32_t contentId ) const;

    void load( const std::vector< uint8_t >& unlocks, const std::vector< uint8_t >& clears );
    void restore( Entity::Player& player );
    void onQuest( Entity::Player& player, const Quest& quest );
    bool unlock( Entity::Player& player, uint32_t contentId );
    bool complete( Entity::Player& player, uint32_t contentId );

  private:
    Flags m_unlocks{};
    Flags m_clears{};
  };
}// namespace Sapphire::World
