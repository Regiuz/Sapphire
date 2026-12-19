#pragma once

#include <Network/GamePacket.h>
#include <Network/PacketDef/Zone/ServerZoneDef.h>
#include "Actor/Player.h"
#include "Inventory/Item.h"
#include <ForwardsCommon.h>

namespace Sapphire::Network::Packets::WorldPackets::Server
{

  /**
  * @brief The update inventory-slot packet.
  */
  class UpdateInventorySlotPacket : public ZoneChannelPacket< FFXIVIpcUpdateItem >
  {
  public:
    UpdateInventorySlotPacket( uint32_t playerId, uint16_t slot, uint16_t storageId, const Item& item, uint32_t contextId ) :
      ZoneChannelPacket< FFXIVIpcUpdateItem >( playerId, playerId )
    {
      initialize( slot, storageId, item, contextId );
    };

    UpdateInventorySlotPacket( uint32_t playerId, uint16_t slot, uint16_t storageId, uint32_t contextId ) :
      ZoneChannelPacket< FFXIVIpcUpdateItem >( playerId, playerId )
    {
      initialize( slot, storageId, contextId );
    };

  private:
    void initialize( uint16_t slot, uint16_t storageId, const Item& item, uint32_t contextId )
    {
      m_data.contextId = contextId;
      m_data.item.storageId = storageId;
      m_data.item.catalogId = item.getId();
      m_data.item.stack = item.getStackSize();
      m_data.item.containerIndex = slot;
      m_data.item.flags = static_cast< uint8_t >( item.isHq() ? 1 : 0 );
      m_data.item.refine = item.getSpiritbond();
      m_data.item.stain = static_cast< uint8_t >( item.getStain() );
      m_data.item.pattern = item.getPattern();
      m_data.item.durability = item.getDurability();
      m_data.item.signatureId = 0;
      for( size_t i = 0; i < item.materia.size(); ++i )
      {
        m_data.item.materiaType[ i ] = item.materia[ i ].type;
        m_data.item.materiaGrade[ i ] = item.materia[ i ].grade;
      }
    };

    void initialize( uint16_t slot, uint16_t storageId, uint32_t contextId )
    {
      m_data.contextId = contextId;
      m_data.item.storageId = storageId;
      m_data.item.containerIndex = slot;
      m_data.item.stack = 0;
      m_data.item.catalogId = 0;
    };
  };

  inline auto makeSlotUpdate( Entity::Player& player, uint16_t storage, uint16_t slot, uint32_t contextId )
  {
    if( auto item = player.getItemAt( storage, slot ) )
      return std::make_shared< UpdateInventorySlotPacket >( player.getId(), slot, storage, *item, contextId );
    return std::make_shared< UpdateInventorySlotPacket >( player.getId(), slot, storage, contextId );
  }

}
