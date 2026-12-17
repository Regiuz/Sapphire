#pragma once

#include <Common.h>

namespace Sapphire::Inventory
{
  // Crystal types are one-based. The item sheet has gil immediately before the shards.
  constexpr uint32_t crystalItemId( Common::CrystalType type )
  {
    return static_cast< uint32_t >( type ) + 1;
  }

  constexpr bool isCrystal( uint32_t catalogId )
  {
    return catalogId >= crystalItemId( Common::FireShard ) && catalogId <= crystalItemId( Common::WaterCluster );
  }

  constexpr Common::CrystalType crystalType( uint32_t catalogId )
  {
    return static_cast< Common::CrystalType >( catalogId - 1 );
  }

  constexpr uint16_t crystalSlot( uint32_t catalogId )
  {
    return static_cast< uint16_t >( catalogId - crystalItemId( Common::FireShard ) );
  }

  constexpr uint8_t CrystalSlotCount = crystalSlot( crystalItemId( Common::WaterCluster ) ) + 1;
}// namespace Sapphire::Inventory
