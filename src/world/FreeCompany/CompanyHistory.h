#pragma once

#include <algorithm>
#include <cstdint>
#include <string>
#include <vector>
#include <utility>

namespace Sapphire
{
  class CompanyHistory
  {
  public:
    static constexpr size_t MaxEntries = 200;
    static constexpr size_t NameCapacity = 31;
    static constexpr size_t RankCapacity = 45;

    struct Entry
    {
      uint64_t id = 0;
      uint32_t date = 0;
      uint32_t param = 0;
      uint16_t type = 0;
      uint8_t sex = 0;
      std::string name;
      std::string rank;
    };

    std::vector< Entry > entries;

    void add( const Entry& entry )
    {
      entries.insert( entries.begin(), entry );
      if( entries.size() > MaxEntries )
        entries.pop_back();
    }

    std::vector< uint8_t > encode() const
    {
      std::vector< uint8_t > out{ static_cast< uint8_t >( entries.size() ) };
      for( const auto& e : entries )
      {
        putU( out, e.id, 8 );
        putU( out, e.date, 4 );
        putU( out, e.param, 4 );
        putU( out, e.type, 2 );
        putU( out, e.sex, 1 );
        const auto nameLen = static_cast< uint8_t >( std::min( e.name.size(), NameCapacity ) );
        const auto rankLen = static_cast< uint8_t >( std::min( e.rank.size(), RankCapacity ) );
        out.push_back( nameLen );
        out.push_back( rankLen );
        out.insert( out.end(), e.name.begin(), e.name.begin() + nameLen );
        out.insert( out.end(), e.rank.begin(), e.rank.begin() + rankLen );
      }
      return out;
    }

    bool decode( const std::vector< char >& data )
    {
      if( data.empty() )
        return false;
      size_t p = 0;
      const auto count = static_cast< uint8_t >( data[ p++ ] );
      if( count > MaxEntries )
        return false;
      std::vector< Entry > parsed;
      for( uint8_t i = 0; i < count; ++i )
      {
        if( p + 21 > data.size() )
          return false;
        Entry e;
        e.id = getU( data, p, 8 );
        e.date = static_cast< uint32_t >( getU( data, p, 4 ) );
        e.param = static_cast< uint32_t >( getU( data, p, 4 ) );
        e.type = static_cast< uint16_t >( getU( data, p, 2 ) );
        e.sex = static_cast< uint8_t >( getU( data, p, 1 ) );
        const auto nameLen = static_cast< uint8_t >( data[ p++ ] );
        const auto rankLen = static_cast< uint8_t >( data[ p++ ] );
        if( nameLen > NameCapacity || rankLen > RankCapacity || p + nameLen + rankLen > data.size() )
          return false;
        e.name.assign( data.data() + p, data.data() + p + nameLen );
        p += nameLen;
        e.rank.assign( data.data() + p, data.data() + p + rankLen );
        p += rankLen;
        parsed.push_back( std::move( e ) );
      }
      if( p != data.size() )
        return false;
      entries = std::move( parsed );
      return true;
    }

  private:
    static void putU( std::vector< uint8_t >& out, uint64_t v, uint8_t n )
    {
      for( uint8_t i = 0; i < n; ++i )
        out.push_back( static_cast< uint8_t >( ( v >> ( i * 8 ) ) & 0xFF ) );
    }

    static uint64_t getU( const std::vector< char >& data, size_t& p, uint8_t n )
    {
      uint64_t v = 0;
      for( uint8_t i = 0; i < n; ++i )
        v |= static_cast< uint64_t >( static_cast< uint8_t >( data[ p++ ] ) ) << ( i * 8 );
      return v;
    }
  };
}
