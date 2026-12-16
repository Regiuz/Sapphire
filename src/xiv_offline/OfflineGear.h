#pragma once

#include <algorithm>
#include <array>
#include <cstdint>
#include <iomanip>
#include <map>
#include <sstream>
#include <vector>

namespace Sapphire::Common::OfflineGear
{
  using Kit = std::array< uint32_t, 14 >;
  using Outfit = std::array< uint16_t, 14 >;
  inline constexpr int weapon = 0;
  inline constexpr int shield = 1;
  inline constexpr int ring = 11;
  inline constexpr int secondRing = 12;
  inline constexpr size_t capacity = 4096;

  // Identify a piece by catalogue ID and copy. A new job can add items
  // between the launcher opening a bag and the world applying its edits.
  struct Choice
  {
    uint32_t id = 0;
    int copy = 0;
  };

  using Choices = std::array< Choice, 14 >;

  inline std::string write( const Choices& choices )
  {
    std::ostringstream stream;
    stream << "XIVOUTFIT1";
    for( auto choice : choices )
      stream << ' ' << choice.id << ' ' << choice.copy;
    return stream.str();
  }

  inline bool read( std::istream& stream, Choices& choices )
  {
    std::string header;
    if( !( stream >> header ) || header != "XIVOUTFIT1" )
      return false;
    Choices result{};
    for( auto& choice : result )
    {
      if( !( stream >> choice.id >> choice.copy ) || choice.copy < 0 || choice.copy > 1 )
        return false;
    }
    if( !( stream >> std::ws ).eof() )
      return false;
    choices = result;
    return true;
  }

  inline Choice identify( const std::vector< uint32_t >& items, uint16_t number )
  {
    if( !number || number > items.size() )
      return {};
    auto current = items.begin() + number - 1;
    return { *current, std::find( items.begin(), current, *current ) != current };
  }

  inline uint16_t findItem( const std::vector< uint32_t >& items, Choice choice )
  {
    if( !choice.id )
      return 0;
    auto it = std::find( items.begin(), items.end(), choice.id );
    if( choice.copy && it != items.end() )
      it = std::find( it + 1, items.end(), choice.id );
    return it == items.end() ? 0 : static_cast< uint16_t >( it - items.begin() + 1 );
  }

  // Owned rewards compete with the best level kit. Manual choices are applied last.
  template< typename Rank >
  Kit rewardKit( const std::vector< Kit >& kits, const std::vector< uint32_t >& owned, Rank rank )
  {
    Kit result{};
    std::array< int, 14 > scores{};
    for( const auto& kit : kits )
      for( size_t slot = 0; slot < kit.size(); ++slot )
        if( kit[ slot ] )
          scores[ slot ] = rank( kit[ slot ], false ).second;
    for( auto id : owned )
    {
      const auto [ slot, value ] = rank( id, true );
      if( slot >= 0 && slot < static_cast< int >( result.size() ) && value > scores[ slot ] )
      {
        scores[ slot ] = value;
        result[ slot ] = id;
      }
    }
    return result;
  }

  // The world supplies EXD checks and real items. The launcher supplies the
  // same checks from the cached catalogue and previews the resulting outfit.
  template< typename Available, typename OneHanded, typename Acquire >
  Outfit resolve( const std::vector< Kit >& kits, const Outfit& pins, Available available,
                  OneHanded oneHanded, Acquire acquire )
  {
    Outfit result{};
    for( const auto& kit : kits )
    {
      for( int slot = 0; slot < static_cast< int >( kit.size() ); ++slot )
      {
        if( !kit[ slot ] || ( slot == shield && !oneHanded( result[ weapon ] ) ) )
          continue;
        if( auto number = acquire( kit[ slot ], slot ) )
          result[ slot ] = number;
      }
    }
    for( int slot = 0; slot < static_cast< int >( pins.size() ); ++slot )
    {
      const auto number = pins[ slot ];
      if( !number || !available( number, slot ) )
        continue;
      if( ( slot == ring && result[ secondRing ] == number ) || ( slot == secondRing && result[ ring ] == number ) )
        std::swap( result[ ring ], result[ secondRing ] );
      else
        result[ slot ] = number;
    }
    if( !oneHanded( result[ weapon ] ) )
      result[ shield ] = 0;
    else if( !result[ shield ] && !kits.empty() && kits.front()[ shield ] )
      result[ shield ] = acquire( kits.front()[ shield ], shield );
    return result;
  }

  struct Piece
  {
    int slot = 0;
    int itemLevel = 0;
    int level = 0;
    bool oneHanded = false;
    uint64_t jobs = 0;
    std::string name;
    std::string stats;
    bool reward = false;
    std::array< int, 34 > rank{};
  };

  struct Catalogue
  {
    std::map< uint32_t, Piece > pieces;
    std::map< int, Kit > kits;

    static int starterKey( int job, int race, int gender )
    {
      return job * 1000 + 100 + race * 2 + gender;
    }

    static int tierKey( int job, int level )
    {
      return job * 1000 + level;
    }

    void save( std::ostream& out ) const
    {
      out << "XIVKIT2 " << pieces.size() << ' ' << kits.size() << '\n';
      for( const auto& [ id, p ] : pieces )
      {
        out << id << ' ' << p.slot << ' ' << p.itemLevel << ' ' << p.level << ' ' << p.oneHanded << ' '
            << p.jobs << ' ' << std::quoted( p.name ) << ' ' << std::quoted( p.stats ) << ' ' << p.reward;
        for( auto value : p.rank )
          out << ' ' << value;
        out << '\n';
      }
      for( const auto& [ key, kit ] : kits )
      {
        out << key;
        for( auto id : kit )
          out << ' ' << id;
        out << '\n';
      }
    }

    bool load( std::istream& in )
    {
      std::string header;
      size_t count = 0;
      size_t sets = 0;
      if( !( in >> header >> count >> sets ) || ( header != "XIVKIT1" && header != "XIVKIT2" ) || count > 20000 || sets > 1000 )
        return false;
      Catalogue data;
      for( size_t i = 0; i < count; ++i )
      {
        uint32_t id = 0;
        Piece p;
        if( !( in >> id >> p.slot >> p.itemLevel >> p.level >> p.oneHanded >> p.jobs >>
               std::quoted( p.name ) >> std::quoted( p.stats ) ) || !id || p.slot < 0 || p.slot >= 14 )
          return false;
        if( header == "XIVKIT2" )
        {
          if( !( in >> p.reward ) )
            return false;
          for( auto& value : p.rank )
            if( !( in >> value ) )
              return false;
        }
        data.pieces.emplace( id, std::move( p ) );
      }
      for( size_t i = 0; i < sets; ++i )
      {
        int key = 0;
        if( !( in >> key ) )
          return false;
        for( auto& id : data.kits[ key ] )
        {
          if( !( in >> id ) || ( id && !data.pieces.count( id ) ) )
            return false;
        }
      }
      *this = std::move( data );
      return true;
    }
  };
}// namespace Sapphire::Common::OfflineGear
