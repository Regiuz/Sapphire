#pragma once

#include <Actor/BNpc.h>
#include <Actor/Player.h>

namespace Sapphire::World
{
  // Summons and battle chocobos use their owner's current participation.
  // Buddy ownership is separate from enemy claims and quest ownership.
  inline Entity::PlayerPtr fateBuddyOwner( const Entity::Chara& actor )
  {
    if( !actor.isBattleNpc() )
      return nullptr;
    return static_cast< const Entity::BNpc& >( actor ).getBuddyOwner();
  }

  inline Entity::PlayerPtr fateContributor( const Entity::CharaPtr& actor )
  {
    if( !actor )
      return nullptr;
    return actor->isPlayer() ? actor->getAsPlayer() : fateBuddyOwner( *actor );
  }
}
