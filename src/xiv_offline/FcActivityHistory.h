#pragma once
// AdventurerLife: bounded per-observer FC activity history (sidecar persistence).
// Records only real events passed by callers; text format, one entry per line:
//   <timestamp> <company 1..6> <firstSlot 1..256> <secondSlot 1..256> <activity 0..2>
#include <cstdint>
#include <deque>
#include <istream>
#include <sstream>
#include <string>

namespace Sapphire::World::AdventurerLife
{
  class FcActivityHistory
  {
  public:
    enum class Activity : uint8_t { Hunt = 0, Duty = 1, Meeting = 2 };

    struct Entry
    {
      uint32_t timestamp;
      uint8_t company;   // 1..6
      uint16_t firstSlot; // 1..256
      uint16_t secondSlot; // 1..256
      uint8_t activity;  // Activity
    };

    // Throttle repeated sightings of the same pair doing the same activity.
    void record( uint32_t nowSeconds, uint8_t companyKey, uint16_t firstSlot,
                 uint16_t secondSlot, Activity activity )
    {
      if( companyKey < 1 || companyKey > 6 ||
          firstSlot < 1 || firstSlot > 256 ||
          secondSlot < 1 || secondSlot > 256 || firstSlot == secondSlot )
        return;
      for( const auto& e : m_entries )
      {
        bool samePair = ( e.firstSlot == firstSlot && e.secondSlot == secondSlot ) ||
                        ( e.firstSlot == secondSlot && e.secondSlot == firstSlot );
        if( e.company == companyKey && samePair && e.activity == static_cast< uint8_t >( activity ) &&
            nowSeconds >= e.timestamp && nowSeconds - e.timestamp < kPairCooldown )
          return;
      }
      m_entries.push_back( Entry{ nowSeconds, companyKey, firstSlot, secondSlot,
                                  static_cast< uint8_t >( activity ) } );
      if( m_entries.size() > kMaxEntries )
        m_entries.pop_front();
    }

    // Read from the sidecar stream (text, legacy-friendly one-entry-per-line).
    void read( std::istream& in )
    {
      m_entries.clear();
      unsigned ts, c, a, b, act;
      while( in >> ts >> c >> a >> b >> act )
      {
        if( c >= 1 && c <= 6 && a >= 1 && a <= 256 && b >= 1 && b <= 256 &&
            a != b && act <= 2 )
          m_entries.push_back( Entry{ static_cast< uint32_t >( ts ),
                                      static_cast< uint8_t >( c ),
                                      static_cast< uint16_t >( a ),
                                      static_cast< uint16_t >( b ),
                                      static_cast< uint8_t >( act ) } );
        if( m_entries.size() > kMaxEntries )
          m_entries.pop_front();
      }
    }

    // Serialize for the sidecar file. No file IO performed here.
    std::string write() const
    {
      std::ostringstream out;
      for( const auto& e : m_entries )
        out << e.timestamp << ' ' << static_cast< int >( e.company ) << ' '
            << static_cast< int >( e.firstSlot ) << ' '
            << static_cast< int >( e.secondSlot ) << ' '
            << static_cast< int >( e.activity ) << '\n';
      return out.str();
    }

    // Read-only access to the bounded recent history.
    const std::deque< Entry >& recent() const { return m_entries; }
    size_t size() const { return m_entries.size(); }

  private:
    static constexpr size_t kMaxEntries = 24;
    static constexpr uint32_t kPairCooldown = 3600; // seconds
    std::deque< Entry > m_entries;
  };
} // namespace Sapphire::World::AdventurerLife
