#pragma once

#include <array>

#include <Actor/Player.h>
#include <Network/PacketContainer.h>
#include <Network/PacketDef/Zone/ServerZoneDef.h>
#include <Util/UtilMath.h>

namespace Sapphire::Network::Packets::WorldPackets::Server
{
  // 3.3 stores the local party separately. Keep B and C in fixed banks of
  // eight so map markers and alliance targets agree even during a reset.
  using AllianceMembers = std::array< Entity::PlayerPtr, 16 >;

  inline auto makeAllianceUpdate( const Entity::Player& viewer, const AllianceMembers& members )
  {
    auto packet = makeZonePacket< FFXIVIpcUpdateAlliance >( viewer.getId() );
    auto& data = packet->data();
    data.Group[ 0 ] = 0;
    data.Group[ 1 ] = 1;
    data.Group[ 2 ] = 2;
    for( size_t i = 0; i < members.size(); ++i )
    {
      auto& slot = data.Member[ i ];
      slot = {};
      const auto& member = members[ i ];
      if( !member || !member->isConnected() )
        continue;
      const auto& name = member->getName();
      name.copy( slot.Name, sizeof( slot.Name ) - 1 );
      slot.EntityId = member->getId();
      slot.Valid = 1;
      slot.ClassJob = static_cast< uint8_t >( member->getClass() );
      slot.Lv = member->getEffectiveLevel();
      slot.Hp = member->getHp();
      slot.HpMax = member->getMaxHp();
      slot.Sex = member->getGender();
    }
    return packet;
  }

  inline auto makeAlliancePos( const Entity::Player& viewer, const AllianceMembers& members )
  {
    auto packet = makeZonePacket< FFXIVIpcAlliancePos >( viewer.getId() );
    for( size_t i = 0; i < members.size(); ++i )
    {
      auto& slot = packet->data().Member[ i ];
      slot = {};
      const auto& member = members[ i ];
      if( !member || !member->isConnected() || member->getTerritoryId() != viewer.getTerritoryId() )
        continue;
      const auto& pos = member->getPos();
      slot.Valid = 1;
      slot.Pos[ 0 ] = Common::Util::floatToUInt16( pos.x );
      slot.Pos[ 1 ] = Common::Util::floatToUInt16( pos.y );
      slot.Pos[ 2 ] = Common::Util::floatToUInt16( pos.z );
    }
    return packet;
  }
}
