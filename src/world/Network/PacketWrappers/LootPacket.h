#pragma once

#include <Network/GamePacket.h>
#include <Network/PacketDef/Zone/Loot.h>

namespace Sapphire::Network::Packets::WorldPackets::Server
{
  inline auto makeLootActionResult( uint32_t playerId, uint32_t treasureId, uint8_t slot, Client::LootAction choice, uint8_t roll )
  {
    auto pPacket = makeZonePacket< FFXIVIpcLootActionResult >( playerId );
    pPacket->data().TreasureId = treasureId;
    pPacket->data().Slot = slot;
    // The result codes are zero-based, whereas the client's UI sends 1, 2 and 5.
    pPacket->data().Result = static_cast< uint8_t >( choice ) - 1;
    pPacket->data().Roll = choice == Client::LootAction::Pass ? 0 : roll;
    return pPacket;
  }

  inline auto makeLootResult( uint32_t playerId, uint32_t treasureId, uint8_t slot, uint32_t winnerId )
  {
    auto pPacket = makeZonePacket< FFXIVIpcLootResult >( playerId );
    pPacket->data().TreasureId = treasureId;
    pPacket->data().Slot = slot;
    pPacket->data().WinnerId = winnerId;
    return pPacket;
  }
}
