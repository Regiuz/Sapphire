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
    bool sellGilShopItem( Entity::Player& player, uint32_t container, uint32_t slot, uint32_t itemId, uint32_t quantity ) const;
  };
}// namespace Sapphire::World::Manager
