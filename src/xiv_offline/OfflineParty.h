#pragma once

#include "ForwardsZone.h"
#include <set>
#include <string>

namespace Sapphire::World
{
  class CompanionGear;

  // Companion actors are local to the owner's session. They never own a client
  // socket, game account or charainfo row.
  class OfflineParty
  {
  public:
    static void prepareGear();
    static void update( Entity::Player& owner, uint64_t tickCount );
    static void syncLevels( Entity::Player& owner );
    static bool beginDuty( Entity::Player& owner, uint8_t slots );
    static void endDuty( Entity::Player& owner );
    static void resetDuty( Entity::Player& owner );
    static void logout( Entity::Player& owner );
    static void credit( Entity::Player& owner, Entity::BNpc& npc );
    static void creditFate( Entity::Player& owner, uint32_t exp );
    static void creditQuest( Entity::Player& owner, uint32_t gainedExp );
    static Entity::PlayerPtr find( uint32_t id );
    static bool isCompanion( uint32_t id );
    static std::set< Entity::GameObjectPtr > getActionTargets( Entity::Chara& source, bool includeSelf = false, bool includeDead = false );
    static bool canResolveAction( Entity::Chara& source, Entity::Chara& target, bool includeDead = false );
    static bool handleCommand( Entity::Player& owner, const std::string& message );
    static bool dismissByName( Entity::Player& owner, const std::string& name );
    static uint32_t absorb( Entity::Player& owner, uint32_t damage );

  private:
    friend class OfflinePartyTest;

    static void updateGear( Entity::Player& owner, std::size_t slotIndex );
    static void awardExp( Entity::Player& owner, uint32_t amount, bool quest );
    static void refreshStats( Entity::Player& member, CompanionGear& gear, bool restore = true );
    static void refreshLineup( Entity::Player& owner );
    static void configureMember( Entity::Player& owner, std::size_t slotIndex );
    static bool summon( Entity::Player& owner, std::size_t slotIndex );
  };
}// namespace Sapphire::World
