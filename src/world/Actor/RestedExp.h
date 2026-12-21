#pragma once

#include <algorithm>
#include <cstdint>

namespace Sapphire::World
{
  // RestPoint is shared by all classes and measured in seconds, even at level cap.
  struct RestedExp
  {
    static constexpr uint32_t Capacity = 7 * 24 * 60 * 60;
    uint32_t seconds = 0;
    uint64_t checkedAt = 0;
    uint32_t pending = 0;

    void restore( uint32_t saved, uint64_t lastSave, uint64_t now, bool sanctuary )
    {
      seconds = std::min( Capacity, saved );
      if( sanctuary && lastSave && now > lastSave )
        seconds += static_cast< uint32_t >( std::min< uint64_t >( Capacity - seconds, now - lastSave ) );
      checkedAt = now;
      pending = 0;
    }

    // One full bank supplies one actual level of bonus EXP. Convert only
    // the rested half of the base award, independently of other bonuses.
    uint32_t consume( uint32_t base, uint32_t nextLevel )
    {
      if( !seconds || !nextLevel || !base )
        return 0;
      const uint64_t fullCost = static_cast< uint64_t >( base ) * Capacity / ( 2ull * nextLevel );
      if( fullCost > seconds )
      {
        // The last partial grant truncates to whole EXP before computing
        // the percentage (47 seconds at Lv33 gives +9% on 156).
        const auto remaining = static_cast< uint64_t >( seconds ) * nextLevel / Capacity;
        const auto percent = remaining * 100 / base;
        seconds = 0;
        return static_cast< uint32_t >( percent );
      }
      seconds -= static_cast< uint32_t >( std::max< uint64_t >( 1, fullCost ) );
      return 50;
    }

    bool update( uint64_t now, bool sanctuary )
    {
      const auto elapsed = checkedAt && now > checkedAt ? now - checkedAt : 0;
      checkedAt = now;
      if( !sanctuary )
        return false;
      seconds += static_cast< uint32_t >( std::min< uint64_t >( Capacity - seconds, elapsed ) );
      pending += static_cast< uint32_t >( std::min< uint64_t >( elapsed, Capacity ) );
      if( pending < 10 )
        return false;
      pending %= 10;
      return true;
    }
  };
}
