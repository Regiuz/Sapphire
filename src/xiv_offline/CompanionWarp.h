#pragma once

#include "Network/PacketWrappers/ActorControlPacket.h"
#include "Network/PacketWrappers/PlayerSpawnPacket.h"
#include "Network/PacketWrappers/WarpPacket.h"

namespace Sapphire::World::OfflinePartyDetail
{
  // The owner observes the companion's teleport. WarpStart and OrderMySelf
  // belong to the client that is actually changing areas.
  inline auto companionDeparture( uint32_t actorId, uint16_t territory )
  {
    return Network::Packets::WorldPackets::Server::makeActorControl(
      actorId, Network::ActorControl::ActorDespawnEffect, Common::WARP_TYPE_TELEPO, territory, 0, 0, 1 );
  }

  inline auto companionArrival( uint32_t actorId )
  {
    using namespace Network::Packets::WorldPackets::Server;
    return makeActorControl( actorId, Network::ActorControl::Appear, arrivalAnimation( Common::WARP_TYPE_TELEPO ) );
  }

  using ArrivalPackets = std::vector< Network::Packets::FFXIVPacketBasePtr >;

  inline ArrivalPackets teleportSpawn( const std::shared_ptr< Network::Packets::WorldPackets::Server::PlayerSpawnPacket >& spawn )
  {
    // Recorded observer creates carry 0x20 until Appear reveals the actor.
    spawn->data().Flag |= static_cast< uint32_t >( Common::DisplayFlags::Invisible );
    return { spawn, companionArrival( spawn->getSourceActor() ) };
  }

  inline ArrivalPackets teleportRegroup( Entity::Player& member, Common::Vector3 landing )
  {
    using namespace Network::Packets::WorldPackets::Server;
    // Player::setPos would also emit an untyped position warp.
    member.Chara::setPos( landing, false );
    return { makeWarp( member.getId(), Common::WARP_TYPE_TELEPO, landing, member.getRot() ),
             companionArrival( member.getId() ) };
  }
}
