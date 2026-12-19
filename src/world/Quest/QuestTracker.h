#pragma once

#include <algorithm>
#include <array>
#include <cstdint>
#include <vector>

namespace Sapphire::World
{
  struct QuestTracker
  {
    // Only the visible slot indexes are part of the existing save format.
    std::array< int16_t, 5 > visible{ -1, -1, -1, -1, -1 };
    std::vector< int16_t > displaced;

    void add( int16_t slot )
    {
      if( slot < 0 || std::find( visible.begin(), visible.end(), slot ) != visible.end() ||
          std::find( displaced.begin(), displaced.end(), slot ) != displaced.end() )
        return;
      auto empty = std::find( visible.begin(), visible.end(), -1 );
      if( empty != visible.end() )
        *empty = slot;
      else
      {
        displaced.push_back( visible.front() );
        std::move( visible.begin() + 1, visible.end(), visible.begin() );
        visible.back() = slot;
      }
    }

    void remove( int16_t slot )
    {
      auto it = std::find( visible.begin(), visible.end(), slot );
      if( it == visible.end() )
      {
        displaced.erase( std::remove( displaced.begin(), displaced.end(), slot ), displaced.end() );
        return;
      }
      if( displaced.empty() )
      {
        std::move( it + 1, visible.end(), it );
        visible.back() = -1;
      }
      else
      {
        std::move_backward( visible.begin(), it, it + 1 );
        visible.front() = displaced.back();
        displaced.pop_back();
      }
    }
  };
}
