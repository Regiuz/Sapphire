#pragma once

#include <ForwardsZone.h>

#include <cstdint>
#include <filesystem>
#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace Sapphire::World
{
  // Opt-in scripted workloads for real-client renderer benchmarks. The launcher selects a scenario
  // with XIV_OFFLINE_BENCHMARK, the character with XIV_OFFLINE_BENCHMARK_ID and a private output
  // directory with XIV_OFFLINE_BENCHMARK_DIR. Without those variables (or outside an offline session)
  // every entry point returns immediately and the server behaves exactly as before.
  //
  // Scripted actors use the visitor actor model: server-only Player objects spawned for the observer,
  // moved with the companion navigation crowd and fighting through the ordinary action manager. They
  // never get a session, character row or save file. Enemies are ordinary BNpcs cloned from a real
  // spawn of the observer's zone.
  class RendererBenchmark
  {
  public:
    enum class Scenario : uint8_t
    {
      Baseline,
      Field,
      CrowdedCity,
      Skirmish,
      PartyBattle,
      MassCombat,
      Traversal,
      CameraOrbit,
      Transition
    };

    struct Config {
      Scenario scenario{ Scenario::Baseline };
      uint64_t characterId{ 0 };
      std::filesystem::path directory;
    };

    // Planned scripted population, excluding the observer and enemies.
    struct Plan {
      uint32_t movers{ 0 };
      uint32_t fighters{ 0 };
      uint32_t groups{ 0 };
      uint32_t enemies{ 0 };
      float moverTravel{ 0.f };
    };

    // Authoritative measurements taken while the window ran.
    struct Metrics {
      uint32_t actors{ 0 };
      uint32_t impacts{ 0 };
      uint32_t heals{ 0 };
      uint32_t attackers{ 0 };
      double maxDisplacement{ 0.0 };
      bool arrived{ false };
      std::vector< std::string > stalled;
      std::vector< std::string > silent;
      std::vector< std::string > unhealed;
    };

    struct Status {
      struct Fighter {
        std::string name;
        uint32_t hits, heals, accepted, rejected, approaches;
        float travel;
      };
      std::vector< Fighter > fighters;
      std::string scenario;
      std::string phase;
      uint64_t elapsedMs{ 0 };
      uint32_t actors{ 0 };
      uint64_t moves{ 0 };
      uint64_t actions{ 0 };
      uint64_t impacts{ 0 };
      uint32_t attackers{ 0 };
      uint64_t heals{ 0 };
      uint32_t territory{ 0 };
      float start[ 3 ]{};
      float position[ 3 ]{};
      double displacement{ 0.0 };
      std::string error;
    };

    static constexpr uint64_t windowMs = 30000;
    static constexpr uint32_t firstActorId = 0x1ffd0000;
    static constexpr uint32_t maxActors = 64;

    static const char* name( Scenario scenario );
    static bool find( std::string_view text, Scenario& scenario );
    // Returns an empty string when all three values describe a valid benchmark.
    static std::string parse( const char* scenario, const char* id, const char* directory, Config& config );
    static Plan plan( Scenario scenario );
    // Returns an empty string when the measured outcome satisfies the scenario.
    static std::string shortfall( Scenario scenario, const Metrics& metrics );
    // The error key exists only for a failed phase.
    static std::string statusJson( const Status& status );

    // True when this process is an offline session that was asked to run a benchmark.
    static bool reserved();
    static bool isActor( uint32_t id );
    static void update( Entity::Player& owner, uint64_t tickCount );
    static void logout( Entity::Player& owner );
    static void addActionTargets( Entity::Chara& source, std::set< Entity::GameObjectPtr >& targets, bool includeSelf );
    static bool canResolveAction( Entity::Chara& source, Entity::Chara& target );
    static void recordImpact( const Entity::Chara& source, const Entity::Chara& target, uint32_t damage, bool periodic );
    static void recordHeal( const Entity::Chara& source, uint32_t before, uint32_t after );

    // OfflineParty grants this class access to its actor factory.
    static Entity::PlayerPtr createActor( Entity::Player& owner, uint32_t id, const std::string& name, uint8_t race,
                                          uint8_t job, uint8_t level );
  };
}// namespace Sapphire::World
