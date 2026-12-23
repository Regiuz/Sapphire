#pragma once

#include <xiv_offline/SimCompanies.h>
#include <map>
#include <xiv_offline/LivingWorld.h>

namespace Sapphire::World::Tests
{
  inline bool testLivingWorldIdentity()
  {
    bool sawMember = false;
    bool sawNonMember = false;
    std::map< uint64_t, const AdventurerLife::CompanyView* > idToPtr;

    for( uint16_t slot = 1; slot <= AdventurerLife::rosterSize; ++slot )
    {
      uint8_t tag[ 6 ] = { 255, 255, 255, 255, 255, 255 };
      LivingWorld::setCompanyTag( tag, slot );
      std::size_t len = 0;
      while( len < 6 && tag[ len ] != 0 ) ++len;
      for( std::size_t i = len; i < 6; ++i )
        if( tag[ i ] != 0 ) return false;

      const AdventurerLife::CompanyView* fc = LivingWorld::companyForSlot( slot );
      if( fc != nullptr )
      {
        if( fc->id == 0 ) return false;
        if( len == 0 ) return false;
        if( len >= sizeof( tag ) || fc->tag != reinterpret_cast< const char* >( tag ) ) return false;
        auto i1 = idToPtr.find( fc->id );
        if( i1 != idToPtr.end() && i1->second != fc ) return false;
        idToPtr[ fc->id ] = fc;
        bool listed = false;
        for( uint16_t m : fc->members )
          if( m == slot )
          {
            listed = true;
            break;
          }
        if( !listed ) return false;
        sawMember = true;
      }
      else
      {
        if( len != 0 ) return false;
        sawNonMember = true;
      }

      const auto en = LivingWorld::enlistment( slot );
      if( en.gc == 0 )
      {
        if( en.rank != 0 ) return false;
      }
      else if( en.gc < 1 || en.gc > 3 || en.rank < 1 || en.rank > 9 )
      {
        return false;
      }
    }
    return sawMember && sawNonMember;
  }

  inline bool testCompanies()
  {
    using namespace AdventurerLife;
    using json = nlohmann::json;

    auto fill = []( Profiles& p, uint8_t level ) {
      for( std::size_t i = 0; i < rosterSize; ++i )
      {
        p[ i ].name = "Dummy" + std::to_string( static_cast< int >( i ) + 1 );
        p[ i ].level = level;
        p[ i ].company = 0;
      }
    };

    // A fixed roster keeps the assertions independent of user-edited membership lists.
    json fixture;
    const char* tags[ 6 ]{ "WISP", "PINE", "RILL", "DUSK", "LARK", "COVE" };
    fixture[ "companies" ] = json::array();
    fixture[ "enlistments" ] = json::array();
    for( int c = 0; c < 6; ++c )
    {
      json members = json::array();
      for( int m = 0; m < 32; ++m ) members.push_back( c * 32 + m + 1 );
      fixture[ "companies" ].push_back( { { "key", c + 1 }, { "tag", tags[ c ] }, { "name", std::string( tags[ c ] ) + " Co" }, { "motto", "Steady hands, quiet hearts." }, { "created", 1380000000 + c * 86400 }, { "rank", 8 - c }, { "alliance", c % 3 + 1 }, { "members", members } } );
    }

    Profiles profiles{};
    fill( profiles, 35 );
    Companies companies;
    if( !companies.read( fixture, profiles ) )
      return false;

    // Stable IDs across reload.
    {
      Profiles p{};
      fill( p, 35 );
      Companies again;
      if( !again.read( fixture, p ) )
        return false;
      for( uint8_t key = 1; key <= 6; ++key )
      {
        const auto* a = companies.view( key );
        const auto* b = again.view( key );
        if( !a || !b || a->id != b->id )
          return false;
      }
    }

    // Exactly 6 FCs, known tags, 192 unique members, 64 without, master first.
    std::set< int > members;
    for( uint8_t key = 1; key <= 6; ++key )
    {
      const auto* rec = companies.view( key );
      if( rec == nullptr )
        return false;
      if( std::string( rec->tag ) != tags[ key - 1 ] )
        return false;
      if( rec->members.empty() || rec->master != profiles[ rec->members.front() - 1 ].name )
        return false;
      for( int slot : rec->members )
      {
        if( slot < 1 || slot > static_cast< int >( rosterSize ) )
          return false;
        if( !members.insert( slot ).second )
          return false;
        if( profiles[ slot - 1 ].company != key )
          return false;
      }
    }
    if( members.size() != 192u )
      return false;
    std::size_t without = 0;
    for( std::size_t i = 0; i < rosterSize; ++i )
    {
      if( profiles[ i ].company == 0 )
        ++without;
      if( profiles[ i ].level != 35 )
        return false;
    }
    if( without != 64u )
      return false;
    for( uint8_t key = 1; key <= 6; ++key )
    {
      const auto* rec = companies.view( key );
      if( rec->members.size() < 3 )
        return false;
      if( rec->rankOf( rec->members.front() ) != CompanyRank::Master )
        return false;
      if( rec->rankOf( rec->members[ 1 ] ) != CompanyRank::Officer ||
          rec->rankOf( rec->members[ 2 ] ) != CompanyRank::Officer )
        return false;
      for( std::size_t i = 3; i < rec->members.size(); ++i )
        if( rec->rankOf( rec->members[ i ] ) != CompanyRank::Member )
          return false;
      if( rec->rankOf( 0 ) != CompanyRank::None )
        return false;
      const auto* other = companies.view( key == 6 ? 1 : key + 1 );
      if( other->rankOf( rec->members.front() ) != CompanyRank::None )
        return false;
    }
    if( companies.view( 0 ) != nullptr || companies.view( 7 ) != nullptr )
      return false;

    // Duplicate keys and memberships rejected without mutation.
    {
      json bad = fixture;
      bad[ "companies" ][ 1 ][ "key" ] = 1;
      if( companies.read( bad, profiles ) || !companies.view( 1 ) || companies.view( 1 )->tag != "WISP" )
        return false;
      bad = fixture;
      bad[ "companies" ][ 1 ][ "members" ].push_back( fixture[ "companies" ][ 0 ][ "members" ][ 0 ] );
      if( companies.read( bad, profiles ) )
        return false;
    }

    {
      json j = fixture;
      j[ "enlistments" ] = json::array( { json{ { "slot", 1 }, { "gc", 0 }, { "rank", 0 } },
                                          json{ { "slot", 2 }, { "gc", 2 }, { "rank", 5 } },
                                          json{ { "slot", 256 }, { "gc", 3 }, { "rank", 9 } } } );

      Profiles p{};
      fill( p, 35 );
      Companies c;
      if( !c.read( j, p ) )
        return false;

      if( c.enlistment( 1 ).gc != 0 || c.enlistment( 1 ).rank != 0 )
        return false;
      if( c.enlistment( 2 ).gc != 2 || c.enlistment( 2 ).rank != 5 )
        return false;
      if( c.enlistment( 256 ).gc != 3 || c.enlistment( 256 ).rank != 9 )
        return false;

      for( uint16_t slot = 3; slot <= 255; ++slot )
      {
        auto e = c.enlistment( slot );
        if( e.gc < 1 || e.gc > 3 || e.rank < 1 || e.rank > 9 )
          return false;
      }

      json jg = j;
      jg[ "enlistments" ].push_back( json{ { "slot", 3 }, { "gc", 4 }, { "rank", 1 } } );
      Companies cg;
      if( cg.read( jg, p ) )
        return false;

      json jb = j;
      jb[ "enlistments" ].push_back( json{ { "slot", 257 }, { "gc", 1 }, { "rank", 1 } } );
      Companies cb;
      if( cb.read( jb, p ) )
        return false;

      jb = j;
      jb[ "enlistments" ].push_back( json{ { "slot", 0 }, { "gc", 1 }, { "rank", 1 } } );
      Companies cb0;
      if( cb0.read( jb, p ) )
        return false;

      json jm = j;
      jm[ "companies" ][ 0 ][ "members" ].push_back( 257 );
      Companies cm;
      if( cm.read( jm, p ) )
        return false;

      // Below level 20 there is no default personal GC.
      Profiles p10{};
      fill( p10, 10 );
      Companies c10;
      if( !c10.read( j, p10 ) )
        return false;
      if( c10.enlistment( 3 ).gc != 0 )
        return false;
    }

    return testLivingWorldIdentity();
  }

}// namespace Sapphire::World::Tests
