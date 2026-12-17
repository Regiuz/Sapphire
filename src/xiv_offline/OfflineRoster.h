#pragma once

#include "../common/CommonGen.h"

#include <algorithm>
#include <array>
#include <iomanip>
#include <sstream>
#include <string>

namespace Sapphire::Common::OfflineRoster
{
  inline constexpr std::array< int, 8 > starters{ 1, 2, 3, 4, 5, 6, 7, 26 };
  inline constexpr std::array< const char*, 7 > suggestions{
          "Edric Valmont", "Lyrielle Voss", "Rin Alder", "Kiri Nami", "Oren Flint", "Sera Lune", "Tarin Reed" };
  inline constexpr std::array< const char*, 6 > races{ "Hyur", "Elezen", "Lalafell", "Miqo'te", "Roegadyn", "Au Ra" };

  enum Role
  {
    Automatic,
    Tank,
    Damage,
    Healer
  };

  enum Action
  {
    Attack,
    Heal,
    Guard,
    Wait,
    AutoAttackPartyTarget,
    HealParty
  };

  enum Condition
  {
    Disabled,
    LeaderCritical,
    LeaderWounded,
    LeaderHurt,
    Finish,
    Always,
    LeaderLow,
    PartyCritical,
    PartyWounded,
    PartyLow,
    PartyHurt,
    SelfLowMp,
    EnemyCasting,
    EnemyGroup,
    SelfAfflicted,
    DutyObjective
  };

  enum TargetRange
  {
    Close,
    Mid,
    Max
  };

  inline constexpr std::array< const char*, 4 > roles{ "Auto", "Tank", "Damage", "Healer" };
  inline constexpr std::array< const char*, 3 > spacing{ "Natural", "Close", "Spread" };
  inline constexpr std::array< const char*, 3 > ranges{ "Close", "Mid range", "Max range" };
  inline constexpr std::array< const char*, 16 > conditions{
          "Off", "Leader HP < 35%", "Leader HP < 60%", "Leader HP < 85%", "Enemy HP < 25%", "Always", "Leader HP < 70%",
          "Party HP < 35%", "Party HP < 60%", "Party HP < 70%", "Party HP < 85%", "Self MP < 30%", "Enemy casting",
          "3+ engaged enemies", "Self dispellable debuff", "Duty objective" };
  inline constexpr std::array< const char*, 6 > actions{
          "Attack", "Heal leader", "Guard leader", "Wait", "Auto-attack party target", "Heal lowest HP" };

  struct Rule {
    int condition = Disabled;
    int action = Attack;
    bool outsideCombat = false;

    bool operator==( const Rule& other ) const
    {
      return condition == other.condition && action == other.action && outsideCombat == other.outsideCombat;
    }
  };

  struct Member {
    int job = 0;
    int race = 1;
    bool active = false;
    std::string name;
    int role = Automatic;
    int distance = 0;
    std::array< Rule, 3 > rules{};
    int targetRange = Close;
  };

  using Lineup = std::array< Member, suggestions.size() >;

  // A preferred lineup refers to character-bound slots. Zero keeps automatic selection.
  struct Parties
  {
    unsigned light = 0;
    unsigned full = 0;

    static unsigned count( unsigned slots )
    {
      unsigned result = 0;
      for( ; slots; slots &= slots - 1 )
        ++result;
      return result;
    }

    static Parties read( std::istream& in )
    {
      Parties result;
      if( !( in >> result.light >> result.full ) || ( result.light | result.full ) >= ( 1u << suggestions.size() ) ||
          count( result.light ) > 3 )
        return {};
      return result;
    }

    std::string write() const
    {
      return std::to_string( light ) + " " + std::to_string( full );
    }

    unsigned preferred( unsigned partySize ) const
    {
      return partySize == 4 ? light : partySize == 8 ? full : 0;
    }
  };

  inline int effectiveRole( const Member& member )
  {
    if( member.role != Automatic )
      return member.role;

    switch( static_cast< ClassJob >( member.job ) )
    {
      case ClassJob::Gladiator:
      case ClassJob::Marauder:
      case ClassJob::Paladin:
      case ClassJob::Warrior:
      case ClassJob::Darkknight:
        return Tank;
      case ClassJob::Conjurer:
      case ClassJob::Whitemage:
      case ClassJob::Scholar:
      case ClassJob::Astrologian:
        return Healer;
      default:
        return Damage;
    }
  }

  inline std::array< Rule, 3 > roleRules( const Member& member )
  {
    switch( effectiveRole( member ) )
    {
      case Tank:
        return { Rule{ LeaderWounded, Guard }, Rule{ Always, AutoAttackPartyTarget }, Rule{} };
      case Healer:
        return { Rule{ PartyLow, HealParty, true }, Rule{ Always, Attack }, Rule{} };
      default:
        return { Rule{ Finish, AutoAttackPartyTarget }, Rule{ LeaderCritical, Guard }, Rule{ Always, AutoAttackPartyTarget } };
    }
  }

  inline bool isCaster( int job )
  {
    switch( static_cast< ClassJob >( job ) )
    {
      case ClassJob::Conjurer:
      case ClassJob::Thaumaturge:
      case ClassJob::Whitemage:
      case ClassJob::Blackmage:
      case ClassJob::Arcanist:
      case ClassJob::Summoner:
      case ClassJob::Scholar:
      case ClassJob::Astrologian:
        return true;
      default:
        return false;
    }
  }

  inline bool isRanged( int job )
  {
    const auto id = static_cast< ClassJob >( job );
    return isCaster( job ) || id == ClassJob::Archer || id == ClassJob::Bard || id == ClassJob::Machinist;
  }

  inline int defaultRange( const Member& member )
  {
    return isRanged( member.job ) && effectiveRole( member ) != Tank ? Mid : Close;
  }

  inline float attackReach( int job )
  {
    return isRanged( job ) ? 28.f : 4.f;
  }

  inline float targetDistance( const Member& member )
  {
    // Leave room for crowd separation and a moving target inside actual action reach.
    const float reach = attackReach( member.job );
    if( member.targetRange == Max )
      return reach - ( reach > 4.f ? 1.5f : 0.5f );
    if( member.targetRange == Mid )
      return std::max( 2.6f, reach * 0.5f );
    return 1.8f;
  }

  inline void applyDefaults( Member& member )
  {
    member.rules = roleRules( member );
    member.targetRange = defaultRange( member );
  }

  struct CombatState
  {
    int mpPercent{ 100 };
    bool enemyCasting{ false };
    size_t engaged{ 0 };
    bool afflicted{ false };
    bool objective{ false };
  };

  inline int decide( const Member& member, int leaderHp, int enemyHp, bool guardReady, bool inCombat, bool hasEnemy,
                     int partyHp = 100, const CombatState& combat = {} )
  {
    const bool match[]{ false, leaderHp < 35, leaderHp < 60, leaderHp < 85, hasEnemy && enemyHp < 25, true, leaderHp < 70,
                        partyHp < 35, partyHp < 60, partyHp < 70, partyHp < 85, combat.mpPercent < 30,
                        hasEnemy && combat.enemyCasting, combat.engaged >= 3, combat.afflicted, hasEnemy && combat.objective };
    static_assert( std::size( match ) == conditions.size() );
    for( const auto& rule : member.rules )
    {
      if( ( !inCombat && !rule.outsideCombat ) || !match[ rule.condition ] ||
          ( rule.action == AutoAttackPartyTarget && ( !inCombat || !hasEnemy ) ) ||
          ( rule.action == Attack && !hasEnemy ) || ( rule.action == Heal && leaderHp >= 100 ) ||
          ( rule.action == HealParty && partyHp >= 100 ) || ( rule.action == Guard && !guardReady ) )
        continue;
      return rule.action;
    }
    if( !inCombat )
      return Wait;
    if( effectiveRole( member ) == Healer && leaderHp < 70 )
      return Heal;
    if( effectiveRole( member ) == Tank && leaderHp < 60 && guardReady )
      return Guard;
    return hasEnemy ? Attack : Wait;
  }

  inline bool starter( int job )
  {
    return std::find( starters.begin(), starters.end(), job ) != starters.end();
  }

  inline bool validName( const std::string& name )
  {
    if( name.size() < 2 || name.size() > 20 )
      return false;

    bool previousLetter = false;
    for( char c : name )
    {
      if( ( c >= 'A' && c <= 'Z' ) || ( c >= 'a' && c <= 'z' ) )
        previousLetter = true;
      else if( previousLetter && ( c == ' ' || c == '-' || c == '\'' ) )
        previousLetter = false;
      else
        return false;
    }
    return previousLetter;
  }

  inline std::string key( std::string name )
  {
    for( char& c : name )
    {
      if( c >= 'A' && c <= 'Z' )
        c += 'a' - 'A';
    }
    return name;
  }

  inline Lineup read( std::istream& in )
  {
    Lineup result{};
    std::string line;
    if( !std::getline( in, line ) )
      return result;

    const bool partyHealing = line == "XIVPARTY6";
    const bool autoAttack = partyHealing || line == "XIVPARTY5";
    const bool extended = autoAttack || line == "XIVPARTY4";
    const bool tactics = extended || line == "XIVPARTY3";
    if( !tactics && line != "XIVPARTY2" )
    {
      // The first launcher stored three job IDs on one line.
      std::istringstream legacy( line );
      int job;
      for( int i = 0; i < 3 && legacy >> job; ++i )
      {
        if( job > 0 && job <= 33 )
        {
          result[ i ] = { job, i + 1, true, suggestions[ i ] };
          applyDefaults( result[ i ] );
        }
      }
      return result;
    }

    for( auto& slot : result )
    {
      if( !std::getline( in, line ) )
        break;
      std::istringstream row( line );
      Member member;
      if( row >> member.job >> member.race >> member.active >> std::quoted( member.name ) && member.job > 0 &&
          member.job <= 33 && member.race >= 1 && member.race <= static_cast< int >( races.size() ) &&
          validName( member.name ) )
      {
        slot = member;
        applyDefaults( slot );
        if( !tactics || !( row >> member.role >> member.distance ) || member.role < 0 || member.role > Healer ||
            member.distance < 0 || member.distance >= static_cast< int >( spacing.size() ) )
          continue;

        member.targetRange = defaultRange( member );
        if( extended && ( !( row >> member.targetRange ) || member.targetRange < Close || member.targetRange > Max ) )
          continue;
        bool valid = true;
        for( auto& rule : member.rules )
        {
          if( !( row >> rule.condition >> rule.action ) || ( extended && !( row >> rule.outsideCombat ) ) ||
              rule.condition < Disabled || rule.condition > ( partyHealing ? DutyObjective : LeaderLow ) ||
              rule.action < Attack || rule.action > ( partyHealing ? HealParty : autoAttack ? AutoAttackPartyTarget
                                                                                            : Wait ) )
            valid = false;
        }
        if( !extended && std::all_of( member.rules.begin(), member.rules.end(),
                                      []( const Rule& rule ) { return rule.condition == Disabled; } ) )
          applyDefaults( member );
        if( !partyHealing && extended )
        {
          // Upgrade only exact old presets. A deliberately chosen Attack stays Attack on subsequent saves.
          auto previous = roleRules( member );
          if( effectiveRole( member ) == Tank )
            previous[ 0 ] = { Always, Guard };
          if( effectiveRole( member ) == Healer )
            previous[ 0 ] = { LeaderLow, Heal, true };
          for( auto& rule : previous )
          {
            if( !autoAttack && rule.action == AutoAttackPartyTarget )
              rule.action = Attack;
          }
          if( previous == member.rules )
            member.rules = roleRules( member );
        }
        if( valid )
          slot = member;
      }
    }
    return result;
  }

  inline std::string write( const Lineup& lineup )
  {
    std::ostringstream out;
    out << "XIVPARTY6\n";
    for( const auto& member : lineup )
    {
      out << member.job << ' ' << member.race << ' ' << member.active << ' ' << std::quoted( member.name ) << ' '
          << member.role << ' ' << member.distance << ' ' << member.targetRange;
      for( auto& rule : member.rules )
        out << ' ' << rule.condition << ' ' << rule.action << ' ' << rule.outsideCombat;
      out << '\n';
    }
    return out.str();
  }
}// namespace Sapphire::Common::OfflineRoster
