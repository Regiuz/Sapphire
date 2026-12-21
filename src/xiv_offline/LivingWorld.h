#pragma once

#include <ForwardsZone.h>
#include <set>

namespace Sapphire::World
{
  struct VisitorRules;
  namespace Manager { class FateSmokeTest; }

  class LivingWorld
  {
  public:
    static void update( Entity::Player& owner, uint64_t tickCount );
    static void logout( Entity::Player& owner );

    static bool isVisitor( uint32_t id );
    static void credit( Entity::Player& visitor, Entity::BNpc& mob );
    static void addActionTargets( Entity::Chara& source, std::set< Entity::GameObjectPtr >& targets );
    static bool canResolveAction( Entity::Chara& source, Entity::Chara& target );

  private:
    friend class OfflinePartyTest;
    friend class Manager::FateSmokeTest;

    static void simulate( Entity::Player& owner, uint64_t tickCount, const VisitorRules& rules );
    static Entity::PlayerPtr visitor( const Entity::Player& owner, size_t slot );
  };
}// namespace Sapphire::World
