#pragma once

#include <Common.h>

namespace Sapphire::Network::Packets::WorldPackets::Server
{
  // Saved currency slots are zero-based CurrencyType - 1 values. 3.3 uses its
  // own compact client slot indices, so translate before putting them on the wire.
  // Retired saved slots (Philo, Mytho, Sold) and out of bounds return -1.
  inline constexpr int currencyClientSlot( uint16_t savedSlot )
  {
    switch( savedSlot )
    {
      case Common::Gil - 1:           return 0;
      case Common::StormSeal - 1:     return 1;
      case Common::SerpentSeal - 1:   return 2;
      case Common::FlameSeal - 1:     return 3;
      case Common::WolfMark - 1:      return 4;
      case Common::TomestoneLaw - 1:  return 5;
      case Common::TomestonePoet - 1: return 6;
      case Common::TomestoneLore - 1: return 7;
      case Common::AlliedSeal - 1:    return 8;
      case Common::Mgp - 1:           return 9;
      case Common::TomestoneEso - 1:  return 10;
      default:                       return -1;
    }
  }
}
