#pragma once

#include <Network/GamePacket.h>
#include "Actor/Player.h"
#include <Network/PacketDef/Zone/ServerZoneDef.h>
#include <ForwardsCommon.h>

namespace Sapphire::Network::Packets::WorldPackets::Server
{

  /**
  * @brief Packet sent to set a players state, this impacts which actions he can perform.
  */
  class ConditionPacket : public ZoneChannelPacket< FFXIVIpcCondition >
  {
  public:
    explicit ConditionPacket( const Entity::Player& player ) : ZoneChannelPacket< FFXIVIpcCondition >( player.getId(), player.getId() )
    {
      static_assert( sizeof( m_data.flags ) == Common::ARRSIZE_CONDITION );
      memcpy( m_data.flags, player.getConditions().data(), sizeof( m_data.flags ) );
      m_data.padding = 0;
    }
  };

}
