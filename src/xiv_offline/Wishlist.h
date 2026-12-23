#pragma once

#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <vector>

namespace Sapphire::World
{
  // One 3.3 Wish List per offline character, in insertion order.
  class Wishlist
  {
    static constexpr size_t capacity = 10;
    // Older versions allowed a full catalog page. Keep those lists readable and removable.
    static constexpr size_t legacyCapacity = 20;
    std::filesystem::path m_path;
    std::vector< uint32_t > m_items;
    bool m_valid = true;

  public:
    explicit Wishlist( std::filesystem::path path ) : m_path( std::move( path ) )
    {
      std::ifstream input( m_path );
      if( !input )
      {
        std::error_code ec;
        m_valid = !std::filesystem::exists( m_path, ec ) && !ec;
        return;
      }
      while( input >> std::ws && !input.eof() )
      {
        uint32_t item;
        if( !( input >> item ) || !item || m_items.size() == legacyCapacity ||
            std::find( m_items.begin(), m_items.end(), item ) != m_items.end() )
        {
          m_valid = false;
          break;
        }
        m_items.push_back( item );
      }
      m_valid = m_valid && !input.bad();
      if( !m_valid )
        m_items.clear();
    }

    const auto& items() const { return m_items; }

    bool change( uint32_t item, bool add )
    {
      if( !item || !m_valid )
        return false;
      auto next = m_items;
      auto it = std::find( next.begin(), next.end(), item );
      if( add == ( it != next.end() ) )
        return true;
      if( add && next.size() >= capacity )
        return false;
      if( add )
        next.push_back( item );
      else
        next.erase( it );

      auto tmp = m_path;
      tmp += ".tmp";
      std::ofstream out( tmp );
      for( auto id : next )
        out << id << '\n';
      out.close();
      std::error_code ec;
      if( out )
        std::filesystem::rename( tmp, m_path, ec );
      if( !out || ec )
        return false;
      m_items.swap( next );
      return true;
    }
  };
}
