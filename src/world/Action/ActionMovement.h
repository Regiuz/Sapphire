#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <memory>

#include <Common.h>
#include <Network/CommonActorControl.h>
#include <Util/UtilMath.h>
#include <Network/PacketWrappers/ActorControlPacket.h>

namespace Sapphire::World::Action
{
  // The client interpolates from its local position. Distances are horizontal,
  // in 1/10000 yalms, and durations are in 1/10000 seconds. The speeds are
  // estimates bounded by the standard 600 ms action lock.
  inline std::shared_ptr< Network::Packets::WorldPackets::Server::ActorControlPacket >
  makeActionMovement( uint32_t actorId, const Common::Vector3& from, const Common::Vector3& to, bool gapCloser )
  {
    if( !std::isfinite( from.x ) || !std::isfinite( from.y ) || !std::isfinite( from.z ) ||
        !std::isfinite( to.x ) || !std::isfinite( to.y ) || !std::isfinite( to.z ) )
      return nullptr;

    const float dx = to.x - from.x;
    const float dz = to.z - from.z;
    const float horizontalDistance = std::hypot( dx, dz );
    if( !std::isfinite( horizontalDistance ) || horizontalDistance < 0.01f || horizontalDistance > 1000.0f )
      return nullptr;

    constexpr float DashSpeed = 40.0f; // yalms per second for gap closers
    constexpr float PullSpeed = 25.0f; // yalms per second for pulls
    constexpr float MinDuration = 0.12f; // seconds
    constexpr float MaxDuration = 0.6f; // seconds

    const uint16_t rotation = Common::Util::floatToUInt16Rot( std::atan2( dx, dz ) );
    const uint32_t distance = static_cast< uint32_t >( std::lround( horizontalDistance * 10000.0f ) );
    const float duration = std::clamp( horizontalDistance / ( gapCloser ? DashSpeed : PullSpeed ),
                                       MinDuration, MaxDuration );
    const uint32_t durationTicks = static_cast< uint32_t >( std::lround( duration * 10000.0f ) );

    return Network::Packets::WorldPackets::Server::makeActorControl(
      actorId,
      Network::ActorControl::ForcedMovement,
      static_cast< uint32_t >( rotation ),
      distance,
      durationTicks,
      gapCloser ? 1u : 0u );
  }

} // namespace Sapphire::World::Action
