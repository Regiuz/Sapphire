#include "TestSuites.h"

#include <Logging/Logger.h>
#include <nlohmann/json.hpp>
#include <xiv_offline/RendererBenchmark.h>

namespace Sapphire::World::Tests
{
  namespace
  {
    using Benchmark = RendererBenchmark;

    bool reject( const char* what, const char* scenario, const char* id, const char* directory )
    {
      Benchmark::Config config;
      if( Benchmark::parse( scenario, id, directory, config ).empty() )
      {
        Logger::error( "Renderer benchmark accepted {0}", what );
        return false;
      }
      return true;
    }

    Benchmark::Metrics complete( Benchmark::Scenario scenario )
    {
      const auto plan = Benchmark::plan( scenario );
      Benchmark::Metrics metrics;
      metrics.actors = plan.movers + plan.fighters;
      metrics.attackers = plan.fighters;
      metrics.impacts = plan.fighters * 3;
      metrics.heals = plan.fighters ? 1 : 0;
      metrics.arrived = scenario == Benchmark::Scenario::Transition;
      metrics.maxDisplacement = scenario == Benchmark::Scenario::Traversal ? 25.0 : 0.5;
      return metrics;
    }
  }// namespace

  bool testRendererBenchmark()
  {
    using Scenario = Benchmark::Scenario;
    const char* const directory = "C:\\benchmark\\run";
    const auto fail = []( const char* what ) {
      Logger::error( "Renderer benchmark check failed: {0}", what );
      return false;
    };

    Benchmark::Config config;
    if( !Benchmark::parse( "crowded-city", "18446744073709551615", directory, config ).empty() ||
        config.scenario != Scenario::CrowdedCity || config.characterId != 18446744073709551615ULL )
      return fail( "valid configuration" );

    if( !reject( "a scenario with different case", "Field", "1", directory ) ||
        !reject( "a scenario with trailing text", "field ", "1", directory ) ||
        !reject( "an empty scenario", "", "1", directory ) ||
        !reject( "a missing scenario", nullptr, "1", directory ) ||
        !reject( "a signed id", "field", "+1", directory ) ||
        !reject( "a negative id", "field", "-1", directory ) ||
        !reject( "a hexadecimal id", "field", "0x10", directory ) ||
        !reject( "a zero id", "field", "0", directory ) ||
        !reject( "an overflowing id", "field", "18446744073709551616", directory ) ||
        !reject( "a missing id", "field", nullptr, directory ) ||
        !reject( "a relative directory", "field", "1", "benchmark\\run" ) ||
        !reject( "a root-relative directory", "field", "1", "\\benchmark" ) ||
        !reject( "an empty directory", "field", "1", "" ) )
      return fail( "invalid configuration was accepted" );

    for( uint8_t i = 0; i <= static_cast< uint8_t >( Scenario::Transition ); ++i )
    {
      const auto scenario = static_cast< Scenario >( i );
      Scenario found{};
      if( !Benchmark::find( Benchmark::name( scenario ), found ) || found != scenario )
        return fail( "scenario names do not round trip" );
      if( !Benchmark::shortfall( scenario, complete( scenario ) ).empty() )
        return fail( "a satisfied scenario was rejected" );
    }

    Benchmark::Status status;
    status.scenario = "field";
    status.phase = "running";
    status.error = "stale";
    auto json = nlohmann::json::parse( Benchmark::statusJson( status ) );
    if( json.contains( "error" ) )
      return fail( "an error was reported outside the failed phase" );
    status.phase = "failed";
    status.error.clear();
    json = nlohmann::json::parse( Benchmark::statusJson( status ) );
    if( !json.contains( "error" ) || json[ "error" ].get< std::string >().empty() )
      return fail( "a failed phase has no error text" );

    auto metrics = complete( Scenario::Skirmish );
    metrics.attackers = 3;
    metrics.silent = { "Ranger 1" };
    if( Benchmark::shortfall( Scenario::Skirmish, metrics ).find( "Ranger 1" ) == std::string::npos )
      return fail( "a silent fighter is not named" );

    metrics = complete( Scenario::PartyBattle );
    metrics.unhealed = { "Medic 1" };
    if( Benchmark::shortfall( Scenario::PartyBattle, metrics ).empty() )
      return fail( "a healer without a heal was accepted" );

    metrics = complete( Scenario::MassCombat );
    metrics.attackers = 11;
    if( Benchmark::shortfall( Scenario::MassCombat, metrics ).empty() )
      return fail( "mass combat accepted eleven of twelve fighters" );

    metrics = complete( Scenario::Traversal );
    metrics.maxDisplacement = 10.0;
    if( Benchmark::shortfall( Scenario::Traversal, metrics ).empty() )
      return fail( "traversal accepted an observer that barely moved" );

    metrics = complete( Scenario::CameraOrbit );
    metrics.maxDisplacement = 10.0;
    if( Benchmark::shortfall( Scenario::CameraOrbit, metrics ).empty() )
      return fail( "camera orbit accepted a walking observer" );

    metrics = complete( Scenario::Transition );
    metrics.arrived = false;
    if( Benchmark::shortfall( Scenario::Transition, metrics ).empty() )
      return fail( "transition accepted an observer that never arrived" );

    metrics = complete( Scenario::CrowdedCity );
    metrics.actors = 23;
    if( Benchmark::shortfall( Scenario::CrowdedCity, metrics ).empty() )
      return fail( "crowded city accepted fewer than 24 actors" );

    Logger::info( "Renderer benchmark checks passed" );
    return true;
  }
}// namespace Sapphire::World::Tests
