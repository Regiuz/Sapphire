#pragma once

#include <Common.h>
#include <ForwardsZone.h>

namespace Sapphire::World::Tests
{
  bool testPlayerConditions( Entity::Player& player );
  bool testActionRules( Entity::Player& player, Entity::BNpc& target );
  bool testEncounterDefinitions();
  bool testEncounterInstances();
  bool testSubActors( Entity::BNpc& parent, Entity::Player& viewer );
  bool testQuestBattle( uint32_t questId, uint16_t battleId, bool wipe );
  bool testGridaniaQuests( Sapphire::Territory& territory );
  bool testGilShops( Sapphire::Territory& territory );
  bool testNavigation( Common::Vector3& start );
  bool testDutyFinder( Entity::Player& player );
  bool testParty( const Common::Vector3& start );
}// namespace Sapphire::World::Tests
