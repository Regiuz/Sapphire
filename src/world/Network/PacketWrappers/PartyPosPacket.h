#pragma once

#include <Actor/Player.h>
#include <Network/PacketContainer.h>
#include <Network/PacketDef/Zone/ServerZoneDef.h>
#include <Util/UtilMath.h>

namespace Sapphire::Network::Packets::WorldPackets::Server
{
  inline auto makePartyPos( const Entity::Player& viewer, const std::vector< Entity::PlayerPtr >& members )
  {
    auto packet = makeZonePacket< FFXIVIpcPartyPos >( viewer.getId() );
    auto& slots = packet->data().Member;
    for( size_t i = 0; i < std::size( slots ); ++i )
    {
      slots[ i ] = {};
      if( i >= members.size() || !members[ i ] || !members[ i ]->isConnected() ||
          members[ i ]->getTerritoryId() != viewer.getTerritoryId() )
        continue;
      const auto& pos = members[ i ]->getPos();
      slots[ i ].Valid = 1;
      slots[ i ].Pos[ 0 ] = Common::Util::floatToUInt16( pos.x );
      slots[ i ].Pos[ 1 ] = Common::Util::floatToUInt16( pos.y );
      slots[ i ].Pos[ 2 ] = Common::Util::floatToUInt16( pos.z );
    }
    return packet;
  }
}
