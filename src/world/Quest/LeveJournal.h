#pragma once

#include <array>
#include <cstdint>
#include <vector>

namespace Sapphire::World
{
  // The 3.3 Guildleves payload has 16 fixed slots, including unused ones.
  struct LeveEntry
  {
    enum Sequence : uint8_t { Accepted = 1, Active = 2, Failed = 3, Complete = 255 };
    uint16_t id{};
    uint8_t sequence{};
    uint8_t reserved{};
    uint16_t flags{};
    uint16_t seed{};
    uint8_t clearClass{};
    uint8_t padding{};

    // Keep active/failed states and difficulty in the original save format.
    LeveEntry wire() const
    {
      auto entry = *this;
      if( entry.sequence == Active )
        entry.sequence = Accepted;
      entry.flags = ( flags & 7u ) << 3;
      return entry;
    }
  };
  static_assert( sizeof( LeveEntry ) == 10 );

  struct LeveJournal
  {
    static constexpr uint32_t Period = 12 * 60 * 60;
    static constexpr uint8_t Limit = 100;
    std::array< LeveEntry, 16 > slots{};
    std::array< uint8_t, 200 > completed{};
    uint32_t lastRefresh{};
    uint8_t allowances{};

    LeveEntry* find( uint16_t id );
    bool refresh( uint32_t now );
    bool hasCompleted( uint16_t id ) const;
    void markComplete( uint16_t id );
    std::vector< uint8_t > saveSlots() const;
    void load( const std::vector< uint8_t >& entries, const std::vector< uint8_t >& history,
               uint32_t refreshTime, uint32_t balance );
  };
}
