#pragma once

#include <cstdint>

#include <Exd/ExdData.h>

namespace Sapphire::Entity { class Player; }

namespace Sapphire::World::Tomestones
{
  struct Rewards
  {
    uint32_t poetics = 0;
    uint32_t esoterics = 0;
    uint32_t lore = 0;
  };

  // The legacy names straddle field boundaries in the 3.3 sheet.
  // BeginnerBonusA and ClearA are first-time Poetics and Esoterics.
  // ClearB and MiddleA[0..1] are final Poetics, Esoterics and Lore.
  // Five installments for each currency follow in the same order.
  inline Rewards rewards( const Excel::InstanceContentRewardStruct& r, bool firstClear, bool undersized )
  {
    Rewards out{};

    // First-clear bonuses are additive and still awarded with an undersized party.
    if( firstClear )
    {
      out.poetics += r.BeginnerBonusA;
      out.esoterics += r.ClearA;
    }

    // Regular completion and per-boss rewards are omitted when undersized.
    if( !undersized )
    {
      out.poetics += r.ClearB;
      out.esoterics += r.MiddleA[ 0 ];
      out.lore += r.MiddleA[ 1 ];

      for( uint32_t i = 0; i < 5; ++i )
      {
        out.poetics += r.MiddleA[ 2 + i ];
        out.esoterics += r.MiddleA[ 7 + i ];
        out.lore += r.MiddleA[ 12 + i ];
      }
    }

    return out;
  }

  // Tuesday 08:00 UTC. Unix time starts on a Thursday, 40 hours into the week.
  constexpr uint32_t week( uint64_t unixSeconds )
  {
    return static_cast< uint32_t >( ( unixSeconds + 40 * 3600 ) / ( 7 * 86400 ) );
  }

  void award( Entity::Player& player, Rewards amounts, uint64_t unixSeconds );
}
