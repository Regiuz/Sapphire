#pragma once

#include <algorithm>
#include <array>
#include <cstdint>
#include <ctime>

namespace Sapphire::World
{
  // ARR combat tribes. The four ranks come from the corresponding one-time
  // story quests. Rank zero means the tribe has not been introduced yet.
  struct TribalJournal
  {
    static constexpr uint32_t firstStory[] = { 66754, 66789, 66857, 66911 };
    static constexpr uint16_t thresholds[] = { 0, 150, 360, 510, 720 };

    static constexpr bool supported( uint8_t tribe ) { return tribe >= 1 && tribe <= 4; }

    static constexpr uint32_t dayAt( uint64_t seconds )
    {
      constexpr uint32_t reset = 15 * 3600;
      return seconds < reset ? 0 : static_cast< uint32_t >( ( seconds - reset ) / 86400 );
    }

    static uint32_t today() { return dayAt( std::time( nullptr ) ); }

    uint32_t day{};
    std::array< uint16_t, 4 > reputation{};
    std::array< uint16_t, 12 > accepted{};

    bool canTake( uint16_t quest, uint32_t now ) const
    {
      return quest && ( now > day || ( now == day && !accepted.back() &&
             std::find( accepted.begin(), accepted.end(), quest ) == accepted.end() ) );
    }

    bool accept( uint16_t quest, uint32_t now )
    {
      if( !canTake( quest, now ) )
        return false;
      if( now > day )
      {
        accepted.fill( 0 );
        day = now;
      }
      *std::find( accepted.begin(), accepted.end(), 0 ) = quest;
      return true;
    }

    void abandon( uint16_t quest )
    {
      auto end = std::remove( accepted.begin(), accepted.end(), quest );
      std::fill( end, accepted.end(), 0 );
    }

    bool eligible( uint8_t tribe, uint8_t current, uint8_t required, bool daily ) const
    {
      if( !supported( tribe ) || current > 4 )
        return false;
      if( daily )
        return required && current >= required;
      return current == required && ( !required || reputation[ tribe - 1 ] >= thresholds[ required ] );
    }

    void credit( uint8_t tribe, uint8_t rank, uint16_t amount )
    {
      if( !supported( tribe ) || !rank || rank > 4 )
        return;
      auto& points = reputation[ tribe - 1 ];
      points = static_cast< uint16_t >( std::min< unsigned >( thresholds[ rank ], points + amount ) );
    }
  };
}
