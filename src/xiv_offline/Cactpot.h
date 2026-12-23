#pragma once
#include <algorithm>
#include <array>
#include <cstdint>
#include <random>
#include <string>

namespace Sapphire::Entity { class Player; }

namespace Sapphire::World::Cactpot
{
  constexpr uint32_t BrokerId = 0x250000;
  bool tryOrder( Entity::Player& player, uint32_t eventId, uint32_t order, uint32_t a, uint32_t b );
  void restoreReveals( Entity::Player& player );
  bool tryTalk( Entity::Player& player, uint64_t actorId, uint32_t eventId );
  bool handleCommand( Entity::Player& player, const std::string& command );

  struct Ticket
  {
    uint32_t day = 0;   // day key (caller computes it, resets at 15 UTC)
    uint32_t used = 0;  // tickets bought today (max 3)
    uint32_t board = 0; // 9 decimal digits, permutation of 1..9
    uint32_t mask = 0;  // revealed bit mask, bit i = cell i (0..8)

    static constexpr int PRIZES[ 19 ] = { 10000, 36, 720, 360, 80, 252, 108, 72, 54, 180, 72, 180, 119, 36, 306, 1080, 144, 1800, 3600 };
    static constexpr int LINES[ 8 ][ 3 ] = { { 0, 1, 2 }, { 3, 4, 5 }, { 6, 7, 8 },   // rows 1-3
                                            { 0, 3, 6 }, { 1, 4, 7 }, { 2, 5, 8 },   // cols 4-6
                                            { 0, 4, 8 }, { 2, 4, 6 } };              // diag 7-8

    uint32_t digit( int i ) const { uint32_t d = 1; for( int k = 0; k < 8 - i; ++k ) d *= 10; return ( board / d ) % 10; }
    bool active() const { return mask != 0; }
    static int popcount( uint32_t v ) { int n = 0; while( v ) { v &= v - 1; ++n; } return n; }

    bool valid() const
    {
      if( !used )
        return !board && !mask;
      if( board > 987654321 || mask > 511 )
        return false;
      uint32_t seen = 0;
      for( int i = 0; i < 9; ++i )
      {
        auto d = digit( i );
        if( d < 1 || d > 9 || ( seen >> d ) & 1 )
          return false;
        seen |= 1u << d;
      }
      return used <= 3 && popcount( mask ) <= 4;
    }

    bool buy( uint32_t today, std::mt19937& rng )
    {
      if( active() || day > today ) return false;
      if( day != today ) { day = today; used = 0; }
      if( used >= 3 )
        return false;
      std::array< uint32_t, 9 > digits = { 1, 2, 3, 4, 5, 6, 7, 8, 9 };
      std::shuffle( digits.begin(), digits.end(), rng );
      board = 0;
      for( auto d : digits ) board = board * 10 + d;
      mask = 1u << std::uniform_int_distribution< int >( 0, 8 )( rng );
      ++used;
      return true;
    }

    // The client numbers columns first. Chat commands number rows first.
    static int nativeLine( uint32_t selector )
    {
      if( selector >= 8 )
        return 0;
      static constexpr int MAP[ 8 ] = { 4, 5, 6, 1, 2, 3, 7, 8 };
      return MAP[ selector ];
    }

    static int position( uint32_t x, uint32_t y )
    {
      return x < 3 && y < 3 ? static_cast< int >( y * 3 + x + 1 ) : 0;
    }

    bool visible( int i ) const { return i >= 0 && i < 9 && ( mask & ( 1u << i ) ) != 0; }

    bool pick( int position ) // 1..9, call up to 3 times
    {
      if( !active() || position < 1 || position > 9 || popcount( mask ) >= 4 )
        return false;
      uint32_t bit = 1u << ( position - 1 );
      if( mask & bit )
        return false;
      mask |= bit;
      return true;
    }

    int32_t finish( int line ) // 1..8, returns unboosted reward; -1 on failure
    {
      if( !valid() || popcount( mask ) != 4 || line < 1 || line > 8 )
        return -1;
      int sum = 0;
      for( int i = 0; i < 3; ++i )
        sum += digit( LINES[ line - 1 ][ i ] );
      mask = 0;
      return PRIZES[ sum - 6 ];
    }

    std::string show() const
    {
      std::string s;
      for( int i = 0; i < 9; ++i )
        s.push_back( mask & ( 1u << i ) ? '0' + digit( i ) : '?' );
      return s;
    }
  };

  bool load( Entity::Player& player, Ticket& ticket );
  bool save( Entity::Player& player, const Ticket& ticket, uint32_t newBalance );
}
