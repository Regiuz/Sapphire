#pragma once

#include <algorithm>
#include <cstdint>

namespace Sapphire
{
  class FreeCompany;

  namespace Entity { class Player; }

  namespace World::FcBonuses
  {
    enum Family
    {
      Battle,
      GatheringExp,
      CraftingExp,
      Buddy,
      WolfMarks,
      Seals,
      Attributes,
      Gathering,
      Perception,
      Craftsmanship,
      Control,
      Spiritbond,
      FoodMinutes,
      GearWear,
      WeaknessDuration,
      Teleport,
      Mgp,
      FamilyCount
    };

    unsigned value( const Entity::Player& player, Family family );
    unsigned value( const FreeCompany& fc, Family family, uint64_t now );

    inline uint32_t increase( uint32_t base, uint32_t pct )
    {
      const uint64_t boosted = base + ( static_cast< uint64_t >( base ) * pct ) / 100u;
      return static_cast< uint32_t >( std::min< uint64_t >( boosted, 0xFFFFFFFFu ) );
    }

    inline uint32_t reduce( uint32_t base, uint32_t pct )
    {
      const uint64_t saved = ( static_cast< uint64_t >( base ) * pct ) / 100u;
      return static_cast< uint32_t >( base - std::min< uint64_t >( saved, base ) );
    }
  }
}
