#include "ShopMgr.h"
#include "ItemMgr.h"

#include <Actor/Player.h>
#include <Exd/ExdData.h>
#include <Inventory/Crystal.h>
#include <Inventory/Item.h>
#include <Network/PacketWrappers/EventLogMessagePacket.h>
#include <Service.h>
#include <WorldServer.h>

using namespace Sapphire;
using namespace Sapphire::World::Manager;

namespace
{
  constexpr size_t BuybackSlots = 10;
  constexpr size_t BuybackWords = 16;

  uint32_t getSellPrice( uint32_t price, uint8_t percent )
  {
    return static_cast< uint32_t >( ( static_cast< uint64_t >( price ) * percent + 99 ) / 100 );
  }

  void receipt( Entity::Player& player, uint32_t shopId, uint32_t message, uint32_t itemId, uint32_t quantity, uint32_t total )
  {
    auto packet = Network::Packets::WorldPackets::Server::makeEventLogMessage(
      player.getId(), shopId, message, { itemId, quantity, total } );
    Common::Service< World::WorldServer >::ref().queueForPlayer( player.getCharacterId(), packet );
  }
}// namespace

std::vector< uint32_t > ShopMgr::getGilShopList( Entity::Player& player, uint32_t shopId ) const
{
  auto& exdData = Common::Service< Data::ExdData >::ref();
  auto pShop = exdData.getRow< Excel::Shop >( shopId );
  if( !pShop )
    return {};

  // 3.3 scene 40 reads the command, item count and flags directly from the first three words.
  // Keep the original EXD indices even for entries hidden by the client.
  std::vector< uint32_t > params{ 1, 0, 0 };
  for( auto shopItemId : pShop->data().Item )
  {
    if( !shopItemId )
      break;

    auto pShopItem = exdData.getRow< Excel::ShopItem >( shopItemId );
    if( !pShopItem )
      return {};

    auto pItem = exdData.getRow< Excel::Item >( pShopItem->data().ItemId );
    if( !pItem )
      return {};

    params.push_back( pItem->data().Price );
    ++params[ 1 ];
  }

  if( !params[ 1 ] )
    return {};

  // The client always consumes ten complete buyback records, including unused slots.
  auto offset = params.size();
  params.resize( offset + BuybackSlots * BuybackWords );
  // Opening records are oldest first. Scene 40 sale updates use newest first.
  const auto& sales = player.getSoldItems();
  for( auto it = sales.rbegin(); it != sales.rend(); ++it )
  {
    if( offset == params.size() )
      break;

    const auto& sale = *it;
    params[ offset ] = sale.item->getId();
    params[ offset + 1 ] = sale.quantity;
    params[ offset + 2 ] = sale.unitPrice;
    params[ offset + 5 ] = sale.shopId;
    params[ offset + 8 ] = static_cast< uint32_t >( sale.item->getDurability() ) << 16;
    offset += BuybackWords;
  }
  return params;
}

bool ShopMgr::purchaseGilShopItem( Entity::Player& player, uint32_t shopId, uint32_t index, uint32_t itemId, uint32_t quantity ) const
{
  auto& exdData = Common::Service< Data::ExdData >::ref();
  auto pShop = exdData.getRow< Excel::Shop >( shopId );
  if( !pShop || index >= std::size( pShop->data().Item ) || !quantity || !itemId )
    return false;

  auto shopItemId = pShop->data().Item[ index ];
  if( !shopItemId )
    return false;

  auto pShopItem = exdData.getRow< Excel::ShopItem >( shopItemId );
  if( !pShopItem || pShopItem->data().ItemId != itemId )
    return false;

  auto pItem = exdData.getRow< Excel::Item >( itemId );
  if( !pItem || !pItem->data().Price || quantity > pItem->data().StackMax )
    return false;

  const uint64_t price = static_cast< uint64_t >( pItem->data().Price ) * quantity;
  if( player.getCurrency( Common::CurrencyType::Gil ) < price )
    return false;

  const bool isHq = pShopItem->data().IsHQ;
  // addItem merges stacks before allocating a slot. Avoid a partial purchase when the bags are full.
  if( !Inventory::isCrystal( itemId ) && pItem->data().StackMax > 1 && !player.getFreeSlotsInBags() )
  {
    uint32_t space = 0;
    for( const auto& [ bag, slot ] : player.getSlotsOfItemsInInventory( itemId ) )
    {
      auto pStack = player.getItemAt( bag, slot );
      if( pStack && pStack->isHq() == isHq )
        space += pStack->getMaxStackSize() - pStack->getStackSize();
    }
    if( space < quantity )
      return false;
  }

  if( !player.addItem( itemId, quantity, isHq ) )
    return false;

  player.removeCurrency( Common::CurrencyType::Gil, static_cast< uint32_t >( price ) );
  receipt( player, shopId, 1687, itemId, quantity, static_cast< uint32_t >( price ) );
  return true;
}

bool ShopMgr::sellGilShopItem( Entity::Player& player, uint32_t shopId, uint32_t container, uint32_t slot, uint32_t itemId, uint32_t quantity ) const
{
  if( container > UINT16_MAX || slot > UINT16_MAX || !quantity || quantity > UINT8_MAX )
    return false;

  auto bag = static_cast< Common::InventoryType >( container );
  if( bag > Common::Bag3 && ( !ItemMgr::isArmory( bag ) || bag == Common::ArmorySoulCrystal ) )
    return false;

  auto fromSlot = static_cast< uint16_t >( slot );
  auto pInventoryItem = player.getItemAt( bag, fromSlot );
  if( !pInventoryItem || pInventoryItem->getId() != itemId || pInventoryItem->getStackSize() < quantity || pInventoryItem->isHq() )
    return false;

  auto& exdData = Common::Service< Data::ExdData >::ref();
  auto pItem = exdData.getRow< Excel::Item >( itemId );
  if( !pItem || pItem->data().DisableAbandon )
    return false;

  const auto unitPrice = getSellPrice( pItem->data().Price, pItem->data().SellPriceParam );
  const uint64_t payback = static_cast< uint64_t >( unitPrice ) * quantity;
  if( !payback || payback > UINT32_MAX - player.getCurrency( Common::CurrencyType::Gil ) )
    return false;

  if( quantity == pInventoryItem->getStackSize() )
    player.discardItem( bag, fromSlot );
  else
  {
    pInventoryItem->setStackSize( pInventoryItem->getStackSize() - quantity );
    player.insertInventoryItem( bag, fromSlot, pInventoryItem );
    player.writeItem( pInventoryItem );
  }

  player.addSoldItem( { pInventoryItem, quantity, unitPrice, shopId } );
  player.addCurrency( Common::CurrencyType::Gil, static_cast< uint32_t >( payback ) );
  receipt( player, shopId, 1688, itemId, quantity, static_cast< uint32_t >( payback ) );
  return true;
}

bool ShopMgr::buyBackItem( Entity::Player& player, uint32_t index, uint32_t quantity, uint32_t unitPrice ) const
{
  auto& sales = player.getSoldItems();
  if( index >= sales.size() || !quantity )
    return false;

  auto& sale = sales[ index ];
  const auto id = sale.item->getId();
  const uint64_t total = static_cast< uint64_t >( sale.unitPrice ) * quantity;
  if( quantity > sale.quantity || unitPrice != sale.unitPrice || total > player.getCurrency( Common::CurrencyType::Gil ) ||
      !player.canReceiveItems( { { id, quantity } } ) )
    return false;

  if( !player.addItem( id, quantity, false, false, true, sale.item.get() ) )
    return false;
  player.removeCurrency( Common::CurrencyType::Gil, static_cast< uint32_t >( total ) );
  sale.quantity -= quantity;
  if( !sale.quantity )
    sales.erase( sales.begin() + index );
  return true;
}

std::vector< uint32_t > ShopMgr::getGilShopUpdate( Entity::Player& player, uint32_t shopId, uint32_t command,
                                                    uint32_t itemId, uint32_t index ) const
{
  auto& exd = Common::Service< Data::ExdData >::ref();
  auto shop = exd.getRow< Excel::Shop >( shopId );
  auto item = exd.getRow< Excel::Item >( itemId );
  if( !shop || !item )
    return {};
  uint32_t count = 0;
  for( auto row : shop->data().Item )
  {
    if( !row )
      break;
    ++count;
  }

  uint32_t owned = 0;
  for( const auto& [ bag, slot ] : player.getSlotsOfItemsInInventory( itemId ) )
    owned += player.getItemAt( bag, slot )->getStackSize();
  if( auto armory = ItemMgr::getCharaEquipSlotCategoryToArmoryId( item->data().Slot ) )
  {
    // getSlotsOfItemsInInventory covers bags and crystals. Gear can go straight to an Armoury Chest page.
    for( uint16_t slot = 0; slot < 25; ++slot )
    {
      auto gear = player.getItemAt( armory, slot );
      if( gear && gear->getId() == itemId )
        owned += gear->getStackSize();
    }
  }

  // 3.3 scene 40 acknowledges a transaction with command 0. Opening stock uses command 1.
  std::vector< uint32_t > params{ 0, command, item->data().Price, itemId, index, count, 0, owned };
  if( command == 1 )
  {
    params.resize( 19 );
    params[ 8 ] = static_cast< uint32_t >( player.getSoldItems().size() );
    return params;
  }

  // Sale updates group each field across ten slots, unlike the opening list's contiguous records.
  params.resize( 179 );
  size_t slot = 8;
  for( const auto& sale : player.getSoldItems() )
  {
    params[ slot ] = sale.item->getId();
    params[ slot + BuybackSlots ] = sale.quantity;
    params[ slot + 2 * BuybackSlots ] = sale.unitPrice;
    params[ slot + 6 * BuybackSlots ] = sale.shopId;
    params[ slot + 9 * BuybackSlots ] = static_cast< uint32_t >( sale.item->getDurability() ) << 16;
    ++slot;
  }
  return params;
}
