#pragma once

#include "OfflineMode.h"

#include <algorithm>
#include <charconv>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <optional>

namespace Sapphire::World
{
  struct OfflineRules {
    // Multipliers are integer percentages. An absent party rate follows monster EXP.
    uint32_t questExp = 100;
    uint32_t monsterExp = 100;
    uint32_t explorationExp = 100;
    uint32_t huntingLogExp = 100;
    // Reserved for rewards from the activities themselves, independent of the equipped job.
    uint32_t craftingExp = 100;
    uint32_t gatheringExp = 100;
    std::optional< uint32_t > partyExp;
    uint32_t questGil = 100;
    uint32_t monsterGil = 0;
    uint32_t lootRolls = 1;

    static const OfflineRules& get()
    {
      static const OfflineRules rules = [] {
        OfflineRules result;
        if( !Common::isOfflineSession() )
          return result;

        auto read = []( const char* name, uint32_t fallback, uint32_t maximum = 2000 ) {
          const auto* value = std::getenv( name );
          if( !value )
            return fallback;
          const auto* end = value + std::strlen( value );
          uint32_t number = 0;
          const auto parsed = std::from_chars( value, end, number );
          return parsed.ec == std::errc{} && parsed.ptr == end && number <= maximum ? number : fallback;
        };
        const auto legacy = read( "XIV_OFFLINE_XP", 100 );
        result.questExp = read( "XIV_OFFLINE_QUESTXP", legacy );
        result.monsterExp = read( "XIV_OFFLINE_KILLXP", legacy );
        result.explorationExp = read( "XIV_OFFLINE_MAPXP", legacy );
        result.huntingLogExp = read( "XIV_OFFLINE_LOGXP", legacy );
        result.craftingExp = read( "XIV_OFFLINE_CRAFTXP", 100 );
        result.gatheringExp = read( "XIV_OFFLINE_GATHERXP", 100 );
        const auto party = read( "XIV_OFFLINE_PARTY_XP", UINT32_MAX );
        if( party != UINT32_MAX )
          result.partyExp = party;
        result.questGil = read( "XIV_OFFLINE_QUESTGIL", 100 );
        result.monsterGil = read( "XIV_OFFLINE_KILLGIL", 0, 9999 );
        result.lootRolls = read( "XIV_OFFLINE_LOOTROLLS", 1, 10 );
        return result;
      }();
      return rules;
    }

    static uint32_t scale( uint32_t base, uint32_t rate )
    {
      const auto scaled = static_cast< uint64_t >( base ) * rate / 100;
      return static_cast< uint32_t >( std::min< uint64_t >( scaled, UINT32_MAX ) );
    }

    uint32_t companionExperience( uint32_t base ) const
    {
      return scale( base, partyExp.value_or( monsterExp ) );
    }
  };
}// namespace Sapphire::World
