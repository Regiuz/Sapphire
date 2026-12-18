#pragma once

#include "Actor/BNpc.h"
#include <Network/GamePacket.h>
#include <Network/PacketDef/Zone/ServerZoneDef.h>
#include <algorithm>
#include <iterator>
#include <vector>

namespace Sapphire::Network::Packets::WorldPackets::Server
{
  // The target's enmity ranking and the player's list of attacking enemies
  // are separate packets. A companion has an actor ID but no client session.
  inline auto makeHateList( uint32_t playerId, const Entity::BNpc* target )
  {
    auto packet = makeZonePacket< FFXIVIpcHateList >( playerId );
    auto& data = packet->data();
    data.Count = 0;
    if( !target || !target->isAlive() )
      return packet;

    std::vector< FFXIVIpcHateList::ZoneProtoDownHate > entries;
    for( const auto& [ id, entry ] : target->getHateList() )
      if( entry->m_hateAmount && entry->m_pChara->isAlive() )
        entries.push_back( { id, entry->m_hateAmount } );

    const auto current = target->getTargetId();
    std::sort( entries.begin(), entries.end(), [ current ]( const auto& a, const auto& b ) {
      if( a.Value != b.Value )
        return a.Value > b.Value;
      if( ( a.Id == current ) != ( b.Id == current ) )
        return a.Id == current;
      return a.Id < b.Id;
    } );
    data.Count = static_cast< uint8_t >( std::min( entries.size(), std::size( data.List ) ) );
    std::copy_n( entries.begin(), data.Count, data.List );
    return packet;
  }

  inline uint8_t enmityRate( uint32_t value, uint32_t highest )
  {
    return highest ? static_cast< uint8_t >( std::min< uint64_t >( 100, 100ULL * value / highest ) ) : 0;
  }
}
