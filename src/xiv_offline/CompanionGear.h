#pragma once

#include <Common.h>
#include "ForwardsZone.h"

#include <array>
#include <map>
#include <string>
#include <vector>

namespace Sapphire::World
{
  // Item numbers stay stable when a companion changes job, levels or syncs down.
  class CompanionGear
  {
  public:
    bool load( const std::string& path, uint64_t ownerId, size_t slot );
    static void exportCatalogue( const std::string& path );
    bool reloadChoices( int job );
    void equip( Entity::Player& member );
    bool isUpgrade( Entity::Player& member, uint32_t itemId ) const;
    bool receive( Entity::Player& member, uint32_t itemId );
    bool select( Entity::Player& member, uint32_t number, bool secondRing );
    std::vector< std::string > describe( Entity::Player& member, bool bag, uint32_t page ) const;
    ItemContainerPtr getEquipped() const { return m_pEquipped; }
    ItemContainerPtr getBag() const { return m_pBag; }

  private:
    using Outfit = std::array< uint16_t, Common::SoulCrystal + 1 >;
    std::string m_path;
    uint64_t m_idBase = 0;
    std::vector< ItemPtr > m_items;
    std::map< int, Outfit > m_choices;
    ItemContainerPtr m_pEquipped;
    ItemContainerPtr m_pBag;
    bool m_dirty = false;
    int m_job = 0;
    int m_level = 0;
    std::string m_lastChoices;

    bool saveChoices( int job, const Outfit& outfit );
    uint16_t acquire( uint32_t id, bool secondRing = false );
    void save();
  };
}// namespace Sapphire::World
