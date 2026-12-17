#include "TestSuites.h"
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

    Logger::info( "Testing encounter definitions and instances" );
    if( !testEncounterDefinitions() || !testEncounterInstances() )
      return false;

    Logger::info( "Testing quest battles and resets" );
    if( !testQuestBattle( 65981, 11, true ) || !testQuestBattle( 65981, 11, false ) ||
        !testQuestBattle( 65697, 14, true ) || !testQuestBattle( 65697, 14, false ) ||
        !testQuestBattle( 65983, 12, true ) || !testQuestBattle( 65983, 12, false ) ||
        !testQuestBattle( 66196, 44, true ) || !testQuestBattle( 66196, 44, false ) ||
        !testQuestBattle( 65879, 45, true ) || !testQuestBattle( 65879, 45, false ) )
      return false;

    Logger::info( "Testing Central Shroud FATEs and Gridania quests" );
    auto pZone = Common::Service< Manager::TerritoryMgr >::ref().getTerritoryByTypeId( 148 );
    if( !pZone || !Manager::FateSmokeTest::run( *pZone ) || !testGridaniaQuests( *pZone ) || !testGilShops( *pZone ) )
      return false;

    Logger::info( "Testing companion navigation and party behavior" );
    Common::Vector3 start{};
    return testNavigation( start ) && testParty( start );
  }
}// namespace

int main( int32_t argc, char* argv[] )
{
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
