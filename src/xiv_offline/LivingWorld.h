#pragma once

#include <ForwardsZone.h>

namespace Sapphire::World
{
  class LivingWorld
  {
  public:
    static void update( Entity::Player& owner, uint64_t tickCount );
    static void logout( Entity::Player& owner );

  private:
    friend class OfflinePartyTest;

    static void simulate( Entity::Player& owner, uint64_t tickCount, size_t population, bool greetings );
    static Entity::PlayerPtr visitor( const Entity::Player& owner, size_t slot );
  };
}// namespace Sapphire::World
