#pragma once

#include <algorithm>
#include <cstdint>

namespace Sapphire::World
{
  // One transient chain per character. The timer in ExpChainMsg is the
  // window for the NEXT eligible kill, in hundredths of a second.
  class ExpChain
  {
  public:
    struct Award
    {
      uint32_t count{};
      uint32_t timer{};
      uint32_t bonus{};
    };

    Award credit( uint64_t nowMs, uint8_t level, uint8_t enemyLevel )
    {
      if( !level || enemyLevel < level )
        return {};

      // The 3.3 streams cover counts 0-4. Use a ten-second window and
      // the maximum 50% bonus from the fifth chain onward.
      constexpr uint32_t timers[] = { 10000, 8000, 6000, 4000, 2000, 1000 };
      constexpr uint32_t bonuses[] = { 0, 20, 25, 30, 40, 50 };
      m_count = nowMs < m_expiresAt ? m_count + 1 : 0;
      const auto tier = std::min( m_count, 5u );
      m_expiresAt = nowMs + timers[ tier ] * 10;
      return { m_count, timers[ tier ], bonuses[ tier ] };
    }

  private:
    uint64_t m_expiresAt{};
    uint32_t m_count{};
  };
}
