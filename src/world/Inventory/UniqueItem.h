#pragma once

#include <Actor/Player.h>
#include <Exd/ExdData.h>
#include <Manager/ItemMgr.h>

namespace Sapphire::Inventory
{
  // Check all player stores even when new items are routed to ordinary bags.
  inline bool uniqueItemConflict( Entity::Player& player, uint32_t id, const Excel::Item& item, uint32_t quantity = 1 )
  {
    if( !item.OnlyOne )
      return false;
    if( quantity != 1 || !player.getSlotsOfItemsInInventory( id ).empty() )
      return true;

    InventoryContainerPair location;
    if( player.isValidInventoryContainer( Common::GearSet0 ) &&
        player.findFirstItemWithId( id, location, { Common::GearSet0 } ) )
      return true;
    const auto armory = static_cast< Common::InventoryType >( World::Manager::ItemMgr::getCharaEquipSlotCategoryToArmoryId( item.Slot ) );
    return armory && player.isValidInventoryContainer( armory ) && player.findFirstItemWithId( id, location, { armory } );
  }
}
