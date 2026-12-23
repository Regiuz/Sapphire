#pragma once

#include <cstdint>

namespace Sapphire::World
{
  struct TribalFate
  {
    uint32_t fate;
    uint32_t item;

    static constexpr TribalFate delivery( uint32_t id )
    {
      switch( id )
      {
        case 66781: return { 557, 7001 };
        case 66800: return { 691, 7002 };
        case 66820: return { 692, 7003 };
        case 66872: return { 586, 7797 };
        case 66900: return { 597, 7802 };
        case 66908: return { 700, 7803 };
        case 66915: return { 572, 7798 };
        case 66932: return { 574, 7804 };
        case 66945: return { 575, 7805 };
        default: return {};
      }
    }

    constexpr uint32_t proof( uint8_t sequence, uint32_t fateId ) const
    {
      return sequence == 255 && fate == fateId ? item : 0;
    }
  };
}
