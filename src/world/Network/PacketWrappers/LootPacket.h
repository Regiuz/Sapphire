#pragma once

#include <Network/GamePacket.h>
#include <Network/PacketDef/Zone/Loot.h>
#include <algorithm>

namespace Sapphire::Network::Packets::WorldPackets::Server
{
  inline auto makeLootItems( uint32_t playerId, const FFXIVIpcCreateTreasure& coffer )
  {
    auto packet = makeZonePacket< FFXIVIpcLootItems >( playerId );
    auto& data = packet->data();
    data.TreasureId = coffer.TreasureId;
    data.ItemCount = std::min< size_t >( coffer.ItemCount, std::size( data.Items ) );
    data.TimeLeft = coffer.TimeLeft;
    data.TimeLimit = coffer.TimeLimit;
    data.TotalTime = coffer.TotalTime;
    std::copy_n( coffer.Items, data.ItemCount, data.Items );
    return packet;
  }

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

  inline auto makeLootResult( uint32_t playerId, uint32_t treasureId, uint8_t slot, uint32_t winnerId, uint8_t roll )
  {
    auto pPacket = makeZonePacket< FFXIVIpcLootResult >( playerId );
    pPacket->data().TreasureId = treasureId;
    pPacket->data().Slot = slot;
    pPacket->data().WinnerId = winnerId ? winnerId : Common::INVALID_GAME_OBJECT_ID;
    pPacket->data().Roll = winnerId ? roll : 0;
    return pPacket;
  }
}
