#pragma once

#include <Network/PacketContainer.h>
#include <Network/PacketDef/Zone/ServerZoneDef.h>
#include <cstring>
#include <string>
#include <vector>

namespace Sapphire::Network::Packets::WorldPackets::Server
{
  static_assert( sizeof( FFXIVIpcName ) == 40 && offsetof( FFXIVIpcName, name ) == 8 );

  inline auto makeNameReply( uint32_t actor, uint64_t contentId, const std::string& name )
  {
    auto packet = makeZonePacket< FFXIVIpcName >( actor );
    auto& reply = packet->data();
    reply.contentId = contentId;
    std::memset( reply.name, 0, sizeof( reply.name ) );
    name.copy( reply.name, sizeof( reply.name ) - 1 );
    return packet;
  }

  struct WishlistResult : FFXIVIpcBasePacket< RequestItemResult >
  {
    uint32_t result;
    uint32_t reserved;
    uint32_t item;
    uint32_t padding;
    uint32_t operation;
    uint32_t unused[11];
  };
  static_assert( sizeof( WishlistResult ) == 64 );
  static_assert( sizeof( FFXIVIpcCatalogSearchResult ) == 176 );
  static_assert( sizeof( FFXIVIpcGetLetterMessageResult ) == 808 );

  inline auto makeWishlistResult( uint32_t actor, uint32_t item, bool add, bool success )
  {
    auto packet = makeZonePacket< WishlistResult >( actor );
    packet->data().item = item;
    packet->data().operation = add ? 1 : 2;
    packet->data().result = success ? 0 : 1;
    return packet;
  }

  inline auto makeWishlistPage( uint32_t actor, uint8_t key, const std::vector< uint32_t >& items )
  {
    auto packet = makeZonePacket< FFXIVIpcCatalogSearchResult >( actor );
    auto& page = packet->data();
    page.RequestKey = key;
    // The solo player's wishlist is the only request. There are no market listings.
    for( size_t i = 0; i < items.size() && i < std::size( page.CatalogList ); ++i )
      page.CatalogList[ i ] = { items[ i ], 0, 1 };
    return packet;
  }

  inline auto makeEmptyLetterPage( uint32_t actor, uint8_t index, uint8_t key )
  {
    auto packet = makeZonePacket< FFXIVIpcGetLetterMessageResult >( actor );
    packet->data().Index = index;
    packet->data().RequestKey = key;
    return packet;
  }
}
