#include "ShopMgr.h"
#include "ItemMgr.h"

#include <Actor/Player.h>
#include <Exd/ExdData.h>
#include <Inventory/Crystal.h>
#include <Inventory/Item.h>
#include <Service.h>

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
  for( const auto& [ itemId, quantity ] : *player.getSoldItems() )
  {
    if( offset == params.size() )
      break;

    auto pItem = exdData.getRow< Excel::Item >( itemId );
    if( !pItem )
      continue;

    params[ offset ] = itemId;
    params[ offset + 1 ] = quantity;
    params[ offset + 2 ] = getSellPrice( pItem->data().Price, pItem->data().SellPriceParam );
    params[ offset + 5 ] = shopId;
    params[ offset + 8 ] = 1000 << 16;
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
  return true;
}

bool ShopMgr::sellGilShopItem( Entity::Player& player, uint32_t container, uint32_t slot, uint32_t itemId, uint32_t quantity ) const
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

  const uint64_t payback = static_cast< uint64_t >( getSellPrice( pItem->data().Price, pItem->data().SellPriceParam ) ) * quantity;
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

  player.addSoldItem( itemId, static_cast< uint8_t >( quantity ) );
  player.addCurrency( Common::CurrencyType::Gil, static_cast< uint32_t >( payback ) );
  return true;
}
