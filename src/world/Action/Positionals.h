#pragma once

#include "ActionLut.h"

#include <cmath>

namespace Sapphire::World::Action
{
  enum class Facing
  {
    Any,
    Front,
    Flank,
    Rear
  };

  inline Facing facingFrom( const Common::Vector3& target, float rotation, const Common::Vector3& attacker )
  {
    const auto offset = attacker - target;
    const auto distance = std::hypot( offset.x, offset.z );
    if( distance < 0.001f )
      return Facing::Any;

    const auto projection = offset.x * std::sin( rotation ) + offset.z * std::cos( rotation );
    constexpr float diagonal = 0.70710678f;
    if( projection >= distance * diagonal )
      return Facing::Front;
    if( projection <= -distance * diagonal )
      return Facing::Rear;
    return Facing::Flank;
  }

  inline uint16_t positionalPotency( const ActionEntry& action, Facing facing )
  {
    switch( facing )
    {
      case Facing::Rear:
        return action.rearPotency;
      case Facing::Flank:
        return action.flankPotency;
      case Facing::Front:
        return action.frontPotency;
      default:
        return 0;
    }
  }
}
