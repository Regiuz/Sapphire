#pragma once

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <vector>

namespace Sapphire::World
{
  struct QuestTracker
  {
    // The first ten bytes retain the legacy five visible slot indexes.
    std::array< int16_t, 5 > visible{ -1, -1, -1, -1, -1 };
    std::vector< int16_t > displaced;

    std::vector< uint8_t > save() const
    {
      std::vector< uint8_t > bytes( sizeof( visible ) + displaced.size() );
      std::memcpy( bytes.data(), visible.data(), sizeof( visible ) );
      std::transform( displaced.begin(), displaced.end(), bytes.begin() + sizeof( visible ),
                      []( int16_t slot ) { return static_cast< uint8_t >( slot ); } );
      return bytes;
    }

    // Rebuild oldest first. Filtering before add also refills gaps left by stale slots.
    template< typename IsActive >
    void restore( const void* data, size_t size, IsActive isActive )
    {
      *this = {};
      if( !data || size < sizeof( visible ) || size > sizeof( visible ) + 30 - visible.size() )
        return;
      const auto bytes = static_cast< const uint8_t* >( data );
      auto append = [&]( int16_t slot ) {
        if( slot >= 0 && slot < 30 && isActive( slot ) )
          add( slot );
      };
      for( size_t i = sizeof( visible ); i < size; ++i )
        append( bytes[ i ] );
      decltype( visible ) tracked;
      std::memcpy( tracked.data(), bytes, sizeof( tracked ) );
      for( auto slot : tracked )
        append( slot );
    }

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
