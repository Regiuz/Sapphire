#pragma once
#include <cstdint>

namespace Sapphire::World::AdventurerLife
{
  enum class CompanyFocus : uint8_t
  { None, Exploration, Dungeons, Crafting, Hunting, Mentoring, General };

  struct FreeCompanyProfile
  {
    const char* name;
    CompanyFocus focus;
    uint8_t activeHourBegin; // inclusive hour 0-23
    uint8_t activeHourEnd;   // exclusive; begin > end means overnight window
    uint8_t recruitMinLevel;
    const char* greeting;
    const char* reply;
  };

  // Key 0 is "no company"; keys 1-6 are stable simulated company keys.
  inline constexpr FreeCompanyProfile FC_PROFILES[7] = {
    { "None",  CompanyFocus::None,       0,  0, 1, "", "" },
    { "WISP",  CompanyFocus::Exploration, 20, 6, 5, "The wilds call, pathfinder!", "Chart it and we'll walk it." },
    { "PINE",  CompanyFocus::Dungeons,   10, 20, 15, "Deepest halls, steady hands.", "Formation's set. Move out." },
    { "RILL",  CompanyFocus::Crafting,    8, 18, 1, "Every thread tells a story.", "Bring me the materials." },
    { "DUSK",  CompanyFocus::Hunting,    18,  4, 20, "The night stirs. Hunt with us.", "Mark it. We ride at dusk." },
    { "LARK",  CompanyFocus::Mentoring,   7, 17, 1, "New roads, new friends!", "First clear's on us." },
    { "COVE",  CompanyFocus::General,     9, 23, 1, "All are welcome at the Cove.", "Pull up a chair." }
  };

  constexpr bool fcIsActive( uint8_t key, uint8_t hour )
  {
    if( !key || key > 6 || hour >= 24 ) return false;
    const auto& p = FC_PROFILES[key];
    return p.activeHourBegin == p.activeHourEnd ? true
      : ( p.activeHourBegin < p.activeHourEnd
            ? ( hour >= p.activeHourBegin && hour < p.activeHourEnd )
            : ( hour >= p.activeHourBegin || hour < p.activeHourEnd ) );
  }

  // Social hubs favour town gatherings; 0 for all other companies.
  constexpr int8_t fcActivityBias( uint8_t key )
  {
    return ( key == 5 || key == 6 ) ? 2 : 0; // LARK, COVE
  }

  constexpr bool sameCompany( uint8_t a, uint8_t b )
  {
    return a != 0 && a <= 6 && a == b;
  }
}
