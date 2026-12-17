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
  struct VisitorRules {
    uint32_t townLimit = 0;
    uint32_t fieldLimit = 0;
    bool greetings = false;
    bool quests = true;
    bool duties = true;
    bool combat = true;
    bool pairedHunts = true;
    bool fates = true;
    bool growth = true;
    uint32_t greetingSeconds = 90;
  };

  struct OfflineRules {
    VisitorRules visitors;
    // Multipliers are integer percentages. An absent party rate follows monster EXP.
    uint32_t questExp = 100;
    uint32_t monsterExp = 100;
    uint32_t explorationExp = 100;
    uint32_t huntingLogExp = 100;
    uint32_t fateExp = 100;
    uint32_t fateGil = 100;
    uint32_t fateSeals = 100;
    uint32_t leveExp = 100;
    uint32_t leveGil = 100;
    // Activity rewards are independent of the equipped job.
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
        result.fateExp = read( "XIV_OFFLINE_FATEXP", 100 );
        result.fateGil = read( "XIV_OFFLINE_FATEGIL", 100 );
        result.fateSeals = read( "XIV_OFFLINE_FATESEALS", 100 );
        result.leveExp = read( "XIV_OFFLINE_LEVEXP", result.questExp );
        result.leveGil = read( "XIV_OFFLINE_LEVEGIL", result.questGil );

        const auto enabled = []( const char* name, bool fallback = true ) {
          const auto* value = std::getenv( name );
          if( value && std::strcmp( value, "true" ) == 0 )
            return true;
          if( value && std::strcmp( value, "false" ) == 0 )
            return false;
          return fallback;
        };
        auto& visitors = result.visitors;
        const auto population = read( "XIV_OFFLINE_POPULATION", 0, 7 );
        visitors.townLimit = read( "XIV_OFFLINE_TOWNCOUNT", population, 7 );
        visitors.fieldLimit = read( "XIV_OFFLINE_FIELDCOUNT", population, 7 );
        visitors.greetings = enabled( "XIV_OFFLINE_GREETINGS", false );
        visitors.quests = enabled( "XIV_OFFLINE_VISITORQUESTS" );
        visitors.duties = enabled( "XIV_OFFLINE_VISITORDUTIES" );
        visitors.combat = enabled( "XIV_OFFLINE_VISITORCOMBAT" );
        visitors.pairedHunts = enabled( "XIV_OFFLINE_VISITORPAIRS" );
        visitors.fates = enabled( "XIV_OFFLINE_VISITORFATES" );
        visitors.growth = enabled( "XIV_OFFLINE_VISITORGROWTH" );
        const auto seconds = read( "XIV_OFFLINE_GREETSECONDS", 90, 300 );
        if( seconds >= 30 )
          visitors.greetingSeconds = seconds;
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
