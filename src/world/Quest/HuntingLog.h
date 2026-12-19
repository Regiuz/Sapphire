#pragma once

#include <cstdint>

namespace Sapphire::World::HuntingLog
{
  // The client indexes the twelve log tabs by category. MonsterNote rows
  // instead use the base class or a million-row block per Grand Company.
  constexpr uint8_t companyCategory( uint8_t company ) { return 7 + company; }

  constexpr uint32_t firstRow( uint8_t category )
  {
    constexpr uint32_t rows[] = { 10001, 20001, 30001, 40001, 50001, 60001, 70001, 260001,
                                  1000001, 2000001, 3000001, 290001 };
    return category < 12 ? rows[ category ] : 0;
  }
}
