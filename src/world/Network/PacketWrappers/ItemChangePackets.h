#pragma once

#include "UpdateInventorySlotPacket.h"
#include "CurrencySlots.h"

namespace Sapphire::Network::Packets::WorldPackets::Server
{
  // 3.3 sends the slot contents first. A new slot gets both CREATE and UPDATE
  // operations, and the final count includes the batch packet itself.
  struct ItemChangePackets
  {
    std::shared_ptr< UpdateInventorySlotPacket > contents;
    std::shared_ptr< ZoneChannelPacket< FFXIVIpcItemOperation > > create;
    std::shared_ptr< ZoneChannelPacket< FFXIVIpcItemOperation > > update;
    std::shared_ptr< ZoneChannelPacket< FFXIVIpcItemOperationBatch > > batch;

    ItemChangePackets( uint32_t playerId, uint32_t sequence, uint16_t storage, uint16_t slot,
                       const Item& item, bool newSlot )
    {
      uint16_t wireSlot = slot;
      if( storage == Common::InventoryType::Currency )
        wireSlot = static_cast< uint16_t >( currencyClientSlot( slot ) );

      contents = std::make_shared< UpdateInventorySlotPacket >( playerId, wireSlot, storage, item, sequence );
      if( newSlot )
      {
        create = makeZonePacket< FFXIVIpcItemOperation >( playerId );
        auto& op = create->data();
        op.contextId = sequence;
        op.operationType = Common::ITEM_OPERATION_TYPE_CREATEITEM;
        op.srcEntity = op.dstEntity = playerId;
        op.srcStorageId = op.dstStorageId = storage;
        op.srcContainerIndex = op.dstContainerIndex = wireSlot;
        op.dstStack = item.getStackSize();
        op.dstCatalogId = item.getId();
      }

      update = makeZonePacket< FFXIVIpcItemOperation >( playerId );
      auto& op = update->data();
      op.contextId = sequence;
      op.operationType = Common::ITEM_OPERATION_TYPE_UPDATEITEM;
      op.srcEntity = playerId;
      op.srcStorageId = storage;
      op.srcContainerIndex = wireSlot;
      op.srcStack = item.getStackSize();
      op.srcCatalogId = item.getId();
      op.dstEntity = Common::INVALID_GAME_OBJECT_ID;
      op.dstStorageId = UINT32_MAX;
      op.dstContainerIndex = -1;

      batch = makeZonePacket< FFXIVIpcItemOperationBatch >( playerId );
      auto& end = batch->data();
      end.contextId = end.operationId = sequence;
      end.operationType = Common::ITEM_OPERATION_TYPE_UPDATEITEM;
      end.packetNum = newSlot ? 3 : 2;
    }
  };
}
