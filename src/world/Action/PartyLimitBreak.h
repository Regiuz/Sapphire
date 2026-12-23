#pragma once

#include <algorithm>
#include <cstdint>
#include <set>

namespace Sapphire::World
{
  // One per party in a duty. Reservations use the cast's result ID, so a
  // rejected second request cannot cancel or spend the first player's cast.
  struct PartyLimitBreak
  {
    static constexpr uint32_t Bar = 10000;
    std::set< uint32_t > members;
    uint32_t bars{}, amount{}, caster{}, result{};
    uint64_t nextTick{};

    uint32_t level() const { return amount / Bar; }

    bool update( uint64_t now, bool combat, bool boss, bool reset )
    {
      const auto oldBars = bars;
      const auto oldAmount = amount;
      const auto base = members.size() >= 8 ? 2u : members.size() >= 4 ? 1u : 0u;
      bars = base && boss ? base + 1 : base;
      amount = reset ? 0u : std::min( amount, bars * Bar );
      if( reset || !members.count( caster ) || bars < oldBars )
        caster = 0;
      if( reset || !combat || !bars )
        nextTick = 0;
      else if( !nextTick )
        nextTick = now + 3000;
      else if( now >= nextTick )
      {
        const auto ticks = 1 + ( now - nextTick ) / 3000;
        nextTick += 3000 * ticks;
        const auto gain = bars == 1 ? 75u : bars == 2 ? 180u : 220u;
        amount = static_cast< uint32_t >( std::min< uint64_t >( bars * Bar, amount + ticks * gain ) );
      }
      return oldBars != bars || oldAmount != amount;
    }

    bool reserve( uint32_t actor, uint32_t sequence )
    {
      if( caster || !level() || !members.count( actor ) )
        return false;
      caster = actor;
      result = sequence;
      return true;
    }

    bool release( uint32_t actor, uint32_t sequence, bool spend )
    {
      if( !caster || caster != actor || result != sequence )
        return false;
      caster = 0;
      if( spend )
        amount = 0;
      return true;
    }
  };
}
