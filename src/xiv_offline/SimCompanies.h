#pragma once
#include "AdventurerLife.h"
#include <algorithm>
#include <array>
#include <cstdint>
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

namespace Sapphire::World::AdventurerLife
{
  class Companies
  {
    static constexpr size_t keyMax = 6;

    std::array< CompanyView, keyMax + 1 > views_{};
    std::array< Enlistment, rosterSize > slots_{};

    static bool getInt( const nlohmann::json& j, const char* name, int64_t min, int64_t max, int64_t& out )
    {
      auto it = j.find( name );
      if( it == j.end() || !it->is_number_integer() )
        return false;
      out = it->get< int64_t >();
      return out >= min && out <= max;
    }

    static bool getStr( const nlohmann::json& j, const char* name, size_t maxLen, std::string& out )
    {
      auto it = j.find( name );
      if( it == j.end() || !it->is_string() )
        return false;
      out = it->get< std::string >();
      return out.size() <= maxLen && out.find( '\0' ) == std::string::npos;
    }

  public:
    bool read( const nlohmann::json& j, Profiles& p )
    {
      std::array< CompanyView, keyMax + 1 > views{};
      std::array< Enlistment, rosterSize > slots{};
      std::array< uint8_t, rosterSize > comp{};
      std::array< bool, rosterSize > seen{};

      if( !j.contains( "companies" ) || !j.at( "companies" ).is_array() )
        return false;
      for( const auto& c : j.at( "companies" ) )
      {
        if( !c.is_object() )
          return false;
        int64_t key, created, rank, alliance;
        std::string name, tag, motto;
        if( !getInt( c, "key", 1, keyMax, key ) ||
            !getInt( c, "created", 1, UINT32_MAX, created ) ||
            !getInt( c, "rank", 1, 8, rank ) ||
            !getInt( c, "alliance", 1, 3, alliance ) ||
            !getStr( c, "name", 21, name ) ||
            !getStr( c, "tag", 5, tag ) ||
            !getStr( c, "motto", 192, motto ) ||
            name.empty() || tag.empty() )
          return false;
        if( !views[ key ].name.empty() )
          return false;
        for( size_t i = 1; i <= keyMax; ++i )
          if( !views[ i ].name.empty() && views[ i ].tag == tag )
            return false;
        CompanyView v{};
        v.id = 0x7ffd000000000000ULL | static_cast< uint64_t >( key );
        v.rank = static_cast< uint8_t >( rank );
        v.alliance = static_cast< uint8_t >( alliance );
        v.created = static_cast< uint32_t >( created );
        v.name = name;
        v.tag = tag;
        v.motto = motto;
        if( c.contains( "members" ) )
        {
          if( !c.at( "members" ).is_array() )
            return false;
          for( const auto& m : c.at( "members" ) )
          {
            if( !m.is_number_integer() )
              return false;
            auto slot = m.get< int64_t >();
            if( slot < 1 || slot > static_cast< int64_t >( rosterSize ) ||
                seen[ slot - 1 ] )
              return false;
            if( p[ slot - 1 ].name.empty() )
              continue;
            seen[ slot - 1 ] = true;
            comp[ slot - 1 ] = static_cast< uint8_t >( key );
            v.members.push_back( static_cast< uint16_t >( slot ) );
          }
        }
        if( !v.members.empty() )
          v.master = p[ v.members.front() - 1 ].name;
        views[ key ] = std::move( v );
      }
      for( size_t slot = 1; slot <= rosterSize; ++slot )
      {
        auto level = p[ slot - 1 ].level;
        if( level >= 20 )
          slots[ slot - 1 ] = { static_cast< uint8_t >( ( slot - 1 ) % 3 + 1 ),
                                static_cast< uint8_t >( std::min< int >( 9, ( level - 20 ) / 3 + 1 ) ) };
      }
      seen.fill( false );
      if( j.contains( "enlistments" ) )
      {
        if( !j.at( "enlistments" ).is_array() )
          return false;
        for( const auto& e : j.at( "enlistments" ) )
        {
          if( !e.is_object() )
            return false;
          int64_t slot, gc, rank;
          if( !getInt( e, "slot", 1, rosterSize, slot ) ||
              !getInt( e, "gc", 0, 3, gc ) ||
              !getInt( e, "rank", 0, 9, rank ) ||
              ( gc == 0 ) != ( rank == 0 ) || seen[ slot - 1 ] )
            return false;
          seen[ slot - 1 ] = true;
          slots[ slot - 1 ] = { static_cast< uint8_t >( gc ), static_cast< uint8_t >( rank ) };
        }
      }
      views_ = std::move( views );
      slots_ = std::move( slots );
      for( size_t slot = 1; slot <= rosterSize; ++slot )
        p[ slot - 1 ].company = comp[ slot - 1 ];
      return true;
    }
    const CompanyView* view( uint8_t key ) const
    {
      return key >= 1 && key <= keyMax && !views_[ key ].members.empty() ? &views_[ key ] : nullptr;
    }
    Enlistment enlistment( uint16_t slot ) const
    {
      return slot >= 1 && slot <= rosterSize ? slots_[ slot - 1 ] : Enlistment{};
    }
    uint8_t company( uint16_t slot, const Profiles& p ) const
    {
      return slot >= 1 && slot <= rosterSize ? p[ slot - 1 ].company : 0;
    }
  };
}// namespace Sapphire::World::AdventurerLife
