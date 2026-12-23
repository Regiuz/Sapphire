#include "TestSuites.h"
#include <cstdlib>
#include "SimulationClock.h"
#include "FateSmokeTest.h"

#include <Logging/Logger.h>
#include <Service.h>
#include <xiv_offline/OfflineMode.h>

#include "Manager/TerritoryMgr.h"
#include "Territory/Territory.h"
#include "WorldServer.h"

using namespace Sapphire;
using namespace Sapphire::World;

namespace
{
  bool runTests()
  {
    using namespace Sapphire::World::Tests;

    if( std::getenv( "XIV_FC_TEST_ONLY" ) || std::getenv( "XIV_ACTION_TEST_ONLY" ) )
    {
      Logger::info( "Running focused party checks" );
      Common::Vector3 start{};
      return testNavigation( start ) && testParty( start );
    }

    Logger::info( "Testing encounter definitions and instances" );
    if( !testEncounterDefinitions() || !testEncounterInstances() )
      return false;

    Logger::info( "Testing quest battles and resets" );
    if( !testQuestBattles() )
      return false;

    Logger::info( "Testing Central Shroud FATEs and Gridania quests" );
    auto pZone = Common::Service< Manager::TerritoryMgr >::ref().getTerritoryByTypeId( 148 );
    if( !pZone || !Manager::FateSmokeTest::run( *pZone ) || !testGridaniaQuests( *pZone ) || !testGilShops( *pZone ) )
      return false;

    Logger::info( "Testing inventory destinations" );
    if( !testInventory() )
      return false;

    Logger::info( "Testing companion navigation and party behavior" );
    Common::Vector3 start{};
    return testNavigation( start ) && testParty( start ) && simulateQuestBattles() && auditQuests();
  }
}// namespace

int main( int32_t argc, char* argv[] )
{
  Common::Service< Common::Util::TimeSource >::set< Tests::SimulationClock >();
  Logger::init( "log/xiv_offline_tests" );
  if( !Common::isOfflineSession() )
  {
    Logger::error( "Run test.cmd to initialize the offline test environment" );
    return 1;
  }

  auto pServer = std::make_shared< WorldServer >( "world.ini" );
  Common::Service< WorldServer >::set( pServer );
  pServer->init( argc, argv );
  if( !pServer->isRunning() )
    return 1;

  bool passed = false;
  try
  {
    passed = runTests();
  } catch( const std::exception& e )
  {
    Logger::error( "Exception during offline tests: {0}", e.what() );
  }

  pServer->shutdown();
  if( !passed )
  {
    Logger::error( "XIV Offline tests failed" );
    return 2;
  }

  Logger::info( "XIV Offline tests passed" );
  return 0;
}
