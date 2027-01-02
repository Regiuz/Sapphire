#include "InventoryMgr.h"

#include <Common.h>
#include "Actor/Player.h"
#include "Inventory/ItemContainer.h"
#include "Inventory/HousingItem.h"
#include "Manager/ItemMgr.h"
#include "Manager/LootTableMgr.h"
#include <Network/PacketDef/Zone/ServerZoneDef.h>
#include <Network/GamePacket.h>
#include <Network/PacketWrappers/CurrencySlots.h>

#include <Database/DatabaseDef.h>
#include <Exd/ExdData.h>
#include <Service.h>

#include "WorldServer.h"
#include "Session.h"
#include "Network/GameConnection.h"

using namespace Sapphire;
using namespace Sapphire::World::Manager;
using namespace Sapphire::Network;
using namespace Sapphire::Network::Packets;
using namespace Sapphire::Network::Packets::WorldPackets::Server;

void InventoryMgr::sendInventoryContainer( Entity::Player& player, ItemContainerPtr container )
{
  auto& server = Common::Service< World::WorldServer >::ref();

  auto sequence = player.getNextInventorySequence();
  auto pMap = container->getItemMap();
  uint32_t itemCount = 0;

  const bool isCurrency = container->getId() == Common::InventoryType::Currency;

  for( auto & itM : pMap )
  {
    if( !itM.second )
      continue;

    const int clientSlot = isCurrency ? currencyClientSlot( static_cast< uint16_t >( itM.first ) ) : -1;
    if( isCurrency && clientSlot < 0 )
      continue;

    itemCount++;

    if( isCurrency || container->getId() == Common::InventoryType::Crystal )
    {
      auto currencyInfoPacket = makeZonePacket< FFXIVIpcGilItem >( player.getId() );
      currencyInfoPacket->data().contextId = sequence;
      currencyInfoPacket->data().item.catalogId = itM.second->getId();
      currencyInfoPacket->data().item.subquarity = 1;
      currencyInfoPacket->data().item.stack = itM.second->getStackSize();
      currencyInfoPacket->data().item.storageId = container->getId();
      currencyInfoPacket->data().item.containerIndex = isCurrency ? static_cast< uint16_t >( clientSlot ) : itM.first;

      server.queueForPlayer( player.getCharacterId(), currencyInfoPacket );
    }
    else
    {
      auto itemInfoPacket = makeZonePacket< FFXIVIpcNormalItem >( player.getId() );
      itemInfoPacket->data().contextId = sequence;
      itemInfoPacket->data().item.storageId = container->getId();
      itemInfoPacket->data().item.containerIndex = itM.first;
      itemInfoPacket->data().item.stack = itM.second->getStackSize();
      itemInfoPacket->data().item.catalogId = itM.second->getId();
      itemInfoPacket->data().item.durability = itM.second->getDurability();
      for( size_t i = 0; i < itM.second->materia.size(); ++i )
      {
        itemInfoPacket->data().item.materiaType[ i ] = itM.second->materia[ i ].type;
        itemInfoPacket->data().item.materiaGrade[ i ] = itM.second->materia[ i ].grade;
      }
      itemInfoPacket->data().item.refine = itM.second->getSpiritbond();
//      itemInfoPacket->data().reservedFlag = itM->second->getReservedFlag();
      // todo: not sure if correct flag?
      itemInfoPacket->data().item.flags = static_cast< uint8_t >( itM.second->isHq() ? 1 : 0 );
      itemInfoPacket->data().item.stain = static_cast< uint8_t >( itM.second->getStain() );
      itemInfoPacket->data().item.pattern = itM.second->getPattern();

      server.queueForPlayer( player.getCharacterId(), itemInfoPacket );
    }
  }

  auto itemSizePacket = makeZonePacket< FFXIVIpcItemSize >( player.getId() );
  itemSizePacket->data().contextId = sequence;
  itemSizePacket->data().size = itemCount;
  itemSizePacket->data().storageId = container->getId();

  server.queueForPlayer( player.getCharacterId(), itemSizePacket );
}



