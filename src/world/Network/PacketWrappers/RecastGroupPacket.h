#pragma once

#include <algorithm>
#include <Network/GamePacket.h>
#include <Network/PacketDef/Zone/ServerZoneDef.h>
#include "Actor/Player.h"

namespace Sapphire::Network::Packets::WorldPackets::Server
{
  class RecastGroupPacket : public ZoneChannelPacket< FFXIVIpcRecastGroup >
  {
  public:
    explicit RecastGroupPacket( const Entity::Player& player ) :
      ZoneChannelPacket< FFXIVIpcRecastGroup >( player.getId(), player.getId() )
    {
      const auto remaining = player.getRecastGroups();
      const auto& durations = player.getRecastGroupsMax();
      // The client counts up from elapsed seconds to the total duration.
      // An expired group must not restart when the player changes territories.
      for( size_t i = 0; i < remaining.size(); ++i )
      {
        const auto duration = remaining[ i ] > 0.f ? durations[ i ] : 0.f;
        m_data.Recast[ i ] = std::max( 0.f, duration - remaining[ i ] );
        m_data.RecastMax[ i ] = duration;
      }
    }
  };
}
