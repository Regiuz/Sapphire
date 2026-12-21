#pragma once

#include <Network/PacketContainer.h>
#include <Network/PacketDef/Zone/ServerZoneDef.h>

namespace Sapphire::Network::Packets::WorldPackets::Server
{
  // The standalone 0x106 lookup is distinct from the bell's 0x1AB/0x1AA
  // sequence. Only the empty roster is supported by the offline server.
  struct FFXIVIpcGetRetainerListResult : FFXIVIpcBasePacket< GetRetainerListResult >
  {
    uint8_t roster[384];
  };
  static_assert( sizeof( FFXIVIpcGetRetainerListResult ) == 384 );

  inline auto makeEmptyRetainerList( uint32_t actor )
  {
    auto packet = makeZonePacket< FFXIVIpcGetRetainerListResult >( actor );
    packet->data() = {};
    return packet;
  }
}
