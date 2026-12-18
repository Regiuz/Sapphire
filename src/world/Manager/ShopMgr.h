#pragma once

#include <ForwardsZone.h>
#include <vector>

namespace Sapphire::World::Manager
{
  class ShopMgr
  {
  public:
    std::vector< uint32_t > getGilShopList( Entity::Player& player, uint32_t shopId ) const;
    bool purchaseGilShopItem( Entity::Player& player, uint32_t shopId, uint32_t index, uint32_t itemId, uint32_t quantity ) const;
    bool sellGilShopItem( Entity::Player& player, uint32_t shopId, uint32_t container, uint32_t slot, uint32_t itemId, uint32_t quantity ) const;
    bool buyBackItem( Entity::Player& player, uint32_t index, uint32_t quantity, uint32_t unitPrice ) const;
    std::vector< uint32_t > getGilShopUpdate( Entity::Player& player, uint32_t shopId, uint32_t command,
                                              uint32_t itemId, uint32_t index ) const;
  };
}// namespace Sapphire::World::Manager
