#pragma once

#include <ForwardsZone.h>

namespace Sapphire::World::Action::Resurrection
{
  constexpr uint16_t Raise = 125;
  constexpr uint16_t Resurrect = 173;
  constexpr uint16_t Ascend = 3603;
  constexpr uint16_t PendingRaise = 148;
  constexpr uint16_t Weakness = 43;
  constexpr uint16_t BrinkOfDeath = 44;

  inline bool isSpell( uint32_t id )
  {
    return id == Raise || id == Resurrect || id == Ascend;
  }

  // With no requested spell, party AI prefers the caster's native revival.
  uint16_t getSpell( Entity::Player& player, uint32_t requested = 0 );
  bool canTarget( Entity::Chara& source, Entity::Chara& target, uint32_t requested = 0 );
  void offer( Entity::Chara& source, Entity::Chara& target, uint32_t spell );
  bool accept( Entity::Player& player );
  bool limitRaise( Entity::Player& player );
}
