#pragma once

#include <algorithm>
#include <stdexcept>
#include <vector>
#include <ForwardsCommon.h>
#include <Network/GamePacket.h>
#include <Network/PacketDef/Zone/ServerZoneDef.h>

namespace Sapphire::Network::Packets::WorldPackets::Server
{
  inline FFXIVPacketBasePtr makeBattleTalk( uint32_t playerId, uint32_t battleTalkId, uint32_t handlerId,
                                           uint8_t kind, uint32_t nameId, uint32_t talkerId, uint32_t time,
                                           const std::vector< uint32_t >& params )
  {
    const auto fill = [ & ]( auto pPacket ) -> FFXIVPacketBasePtr {
      auto& data = pPacket->data();
      data.handlerId = handlerId;
      data.talkerId = talkerId;
      data.kind = kind;
      data.nameId = nameId;
      data.battleTalkId = battleTalkId;
      data.time = time;
      data.numOfArgs = static_cast< uint8_t >( params.size() );
      std::copy( params.begin(), params.end(), data.args );
      return pPacket;
    };

    // The 3.3 dispatcher starts at BattleTalk2, even for dialogue without arguments.
    if( params.size() <= 2 )
      return fill( makeZonePacket< FFXIVIpcBattleTalk2 >( talkerId, playerId ) );
    if( params.size() <= 4 )
      return fill( makeZonePacket< FFXIVIpcBattleTalk4 >( talkerId, playerId ) );
    if( params.size() <= 8 )
      return fill( makeZonePacket< FFXIVIpcBattleTalk8 >( talkerId, playerId ) );
    throw std::invalid_argument( "Too many battle talk arguments" );
  }
}
