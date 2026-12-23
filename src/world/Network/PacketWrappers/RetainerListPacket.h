#pragma once

#include <Network/PacketContainer.h>
#include <Network/PacketDef/Zone/ServerZoneDef.h>

namespace Sapphire::Network::Packets::WorldPackets::Server
{
  // The bell sends eight indexed slots followed by a summary with the
  // same context. Omit uninitialized padding from the occupied-roster clip.
  struct BellRetainerData : FFXIVIpcBasePacket< RetainerData >
  {
    uint32_t context;
    uint32_t reserved;
    uint64_t retainerId;
    uint8_t slot;
    uint8_t unused[55];
  };
  struct BellRetainerList : FFXIVIpcBasePacket< RetainerList >
  {
    uint32_t context;
    uint8_t slots;
    uint8_t capacity;
    uint16_t reserved;
  };
  static_assert( sizeof( BellRetainerData ) == 72 && sizeof( BellRetainerList ) == 8 );

  inline auto makeEmptyBellSlot( uint32_t actor, uint32_t context, uint8_t slot )
  {
    auto packet = makeZonePacket< BellRetainerData >( actor );
    packet->data().context = context;
    packet->data().reserved = UINT32_MAX;
    packet->data().slot = slot;
    return packet;
  }

  inline auto makeBellSummary( uint32_t actor, uint32_t context )
  {
    auto packet = makeZonePacket< BellRetainerList >( actor );
    packet->data().context = context;
    packet->data().slots = 8;
    packet->data().capacity = 2;
    return packet;
  }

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
