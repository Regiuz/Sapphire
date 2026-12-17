#pragma once

#include <algorithm>
#include <array>
#include <cstdint>

#include <Random/RNGMgr.h>
#include <Service.h>

namespace Sapphire::World
{
  // Distribute simultaneous starts across party updates. Draw without replacement
  // so even a pair usually moving together gets distinct reaction times.
  class CompanionReactions
  {
  public:
    static constexpr uint64_t updateInterval = 100;

    uint64_t next( uint64_t tickCount )
    {
      if( tickCount != m_tick || m_index == m_delays.size() )
      {
        auto& rng = Common::Service< Common::Random::RNGMgr >::ref();
        std::shuffle( m_delays.begin(), m_delays.end(), *rng.getRNGEngine() );
        m_tick = tickCount;
        m_index = 0;
      }
      return tickCount + m_delays[ m_index++ ] * updateInterval;
    }

  private:
    std::array< uint8_t, 4 > m_delays{ 0, 1, 2, 3 };
    size_t m_index = m_delays.size();
    uint64_t m_tick = 0;
  };
}// namespace Sapphire::World
