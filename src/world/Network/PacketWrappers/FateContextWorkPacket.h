#pragma once

#include <Network/GamePacket.h>
#include <Network/PacketDef/Zone/ServerZoneDef.h>

namespace Sapphire::Network::Packets::WorldPackets::Server
{
  class FateContextWorkPacket : public ZoneChannelPacket< FFXIVIpcFateContextWork >
  {
  public:
    FateContextWorkPacket( uint32_t playerId, uint16_t fateId, uint8_t progress ) :
      ZoneChannelPacket< FFXIVIpcFateContextWork >( playerId, playerId )
    {
      m_data = {};
      m_data.fateId = fateId;
      m_data.progress = progress;
    }
  };
}
