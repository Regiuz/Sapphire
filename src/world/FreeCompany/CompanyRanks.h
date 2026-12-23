#pragma once

#include <array>
#include <cstring>
#include <vector>
#include <algorithm>
#include <cstdint>
#include <string>

namespace Sapphire
{
  class CompanyRanks
  {
  public:
    static constexpr uint8_t RankCount = 16;
    static constexpr uint8_t MaxRanks = 15;
    static constexpr uint8_t NameCapacity = 45;
    static constexpr uint8_t InactiveSort = 255;

    struct Rank
    {
      std::string name;
      uint8_t sort = InactiveSort;
      std::array< uint8_t, 32 > permissions{};
    };

    std::array< Rank, RankCount > rows;

    CompanyRanks()
    {
      rows[ 0 ] = Rank{ "Master", 0, {} };
      rows[ 1 ] = Rank{ "Officer", 1, {} };
      rows[ 2 ] = Rank{ "Member", 2, {} };
    }

    bool exists( uint8_t id ) const
    {
      return id < RankCount && rows[ id ].sort != InactiveSort;
    }

    bool rename( uint8_t id, const std::string& name )
    {
      if( !exists( id ) || !validName( name ) )
        return false;
      for( uint8_t i = 0; i < RankCount; ++i )
      {
        if( i != id && rows[ i ].sort != InactiveSort && rows[ i ].name == name )
          return false;
      }
      rows[ id ].name = name;
      return true;
    }

    int add( const std::string& name )
    {
      if( !validName( name ) )
        return -1;
      for( uint8_t i = 0; i < RankCount; ++i )
      {
        if( rows[ i ].sort != InactiveSort && rows[ i ].name == name )
          return -1;
      }
      for( uint8_t i = 3; i < MaxRanks; ++i )
      {
        if( rows[ i ].sort == InactiveSort )
        {
          uint8_t nextSort = 0;
          for( const auto& r : rows )
          {
            if( r.sort != InactiveSort && r.sort >= nextSort )
              nextSort = static_cast< uint8_t >( r.sort + 1 );
          }
          rows[ i ] = Rank{ name, nextSort, {} };
          return i;
        }
      }
      return -1;
    }

    bool remove( uint8_t id );
    bool reorder( const std::array< uint8_t, 16 >& sortById );
    bool valid() const;
  private:
    bool validName( const std::string& name ) const;
  };

  inline bool CompanyRanks::remove(uint8_t id) {
      if (id < 3 || id > 14 || !exists(id))
          return false;

      const CompanyRanks backup = *this;
      const uint8_t removedSort = rows[id].sort;

      rows[id] = Rank{};

      for (uint8_t i = 0; i < 16; ++i) {
          if (i == id || rows[i].sort == 255)
              continue;
          if (rows[i].sort > removedSort)
              --rows[i].sort;
      }

      if (!valid()) {
          *this = backup;
          return false;
      }
      return true;
  }

  inline bool CompanyRanks::reorder(const std::array<uint8_t,16>& sortById) {
      CompanyRanks candidate = *this;

      for (uint8_t i = 0; i < 16; ++i) {
          if (!exists(i))
              continue;
          candidate.rows[i].sort = sortById[i];
      }

      if (!candidate.valid())
          return false;

      *this = candidate;
      return true;
  }

  inline bool CompanyRanks::valid() const
  {
    std::array< bool, RankCount > sortSeen{};
    std::array< std::string, RankCount > names{};
    if( !exists( 1 ) || !exists( 2 ) || rows[ 0 ].sort != 0 || exists( MaxRanks ) )
      return false;
    uint8_t count = 0;
    for( uint8_t i = 0; i < rows.size(); ++i )
    {
      if( !exists( i ) )
      {
        if( !rows[ i ].name.empty() )
          return false;
        continue;
      }
      if( !validName( rows[ i ].name ) || rows[ i ].sort >= rows.size() || sortSeen[ rows[ i ].sort ] )
        return false;
      for( uint8_t j = 0; j < count; ++j )
        if( names[ j ] == rows[ i ].name )
          return false;
      names[ count++ ] = rows[ i ].name;
      sortSeen[ rows[ i ].sort ] = true;
    }
    for( uint8_t s = 0; s < count; ++s )
      if( !sortSeen[ s ] )
        return false;
    return true;
  }

  inline bool CompanyRanks::validName( const std::string& name ) const
  {
    if( name.empty() || name.size() > NameCapacity )
      return false;
    bool nonSpace = false;
    for( char c : name )
    {
      if( static_cast< unsigned char >( c ) < 0x20 || static_cast< unsigned char >( c ) == 0x7F )
        return false;
      if( c != ' ' )
        nonSpace = true;
    }
    return nonSpace;
  }
  inline std::vector< uint8_t > encodeRanks( const CompanyRanks& ranks )
  {
    std::vector< uint8_t > out;
    if( !ranks.valid() ) return {};
    out.reserve( CompanyRanks::RankCount * ( 1 + CompanyRanks::NameCapacity + 32 ) );
    for( const auto& row : ranks.rows )
    {
      out.push_back( row.sort );
      std::array< uint8_t, CompanyRanks::NameCapacity > nameBuf{};
      std::memcpy( nameBuf.data(), row.name.data(), row.name.size() );
      out.insert( out.end(), nameBuf.begin(), nameBuf.end() );
      out.insert( out.end(), row.permissions.begin(), row.permissions.end() );
    }
    return out;
  }

  template< typename T >
  inline bool decodeRanks( const std::vector< T >& data, CompanyRanks& ranks )
  {
    if( data.size() != CompanyRanks::RankCount * ( 1 + CompanyRanks::NameCapacity + 32 ) )
      return false;

    size_t off = 0;
    for( auto& row : ranks.rows )
    {
      row.sort = static_cast< uint8_t >( data[ off++ ] );
      std::array< char, CompanyRanks::NameCapacity > nameBuf{};
      std::memcpy( nameBuf.data(), data.data() + off, CompanyRanks::NameCapacity );
      off += CompanyRanks::NameCapacity;
      row.name.assign( nameBuf.data(), strnlen( nameBuf.data(), CompanyRanks::NameCapacity ) );
      std::memcpy( row.permissions.data(), data.data() + off, 32 );
      off += 32;
    }
    return ranks.valid();
  }
}
