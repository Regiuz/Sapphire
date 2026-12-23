#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>

namespace Sapphire::World::Spiritbond
{
  enum class Activity { Combat, Gather, Craft };

  // The 2.35 notes compare i49 in these four duties. Effective levels are estimates.
  inline unsigned combatLevel( unsigned enemy, unsigned duty, unsigned required )
  {
    if( ( duty >= 40001 && duty <= 40012 ) || ( duty >= 50001 && duty <= 50005 ) ) return 0;
    if( duty == 10 || duty == 15 ) return 50;
    if( duty == 17 || duty == 30001 ) return 65;
    return required >= 50 ? std::max( enemy, required + 10 ) : enemy;
  }

  namespace detail
  {
    struct Anchor { int deficit; double value; };

    // Piecewise-linear interpolation over sorted anchors; 0 outside range.
    inline double interp( const Anchor* a, std::size_t n, int deficit )
    {
      if( deficit < a[0].deficit || deficit > a[n - 1].deficit )
        return 0.0;
      for( std::size_t i = 1; i < n; ++i )
      {
        if( deficit <= a[i].deficit )
        {
          const double t = double( deficit - a[i - 1].deficit ) /
                  double( a[i].deficit - a[i - 1].deficit );
          return a[i - 1].value + ( a[i].value - a[i - 1].value ) * t;
        }
      }
      return 0.0;
    }

    // NQ fit to ARR observations, including i49 HQ vs Lv50 (~141 kills).
    // The upper content cutoff and intermediate rates are estimates.
    inline double combatNq( int deficit )
    {
      static const Anchor a[] = {
        { -30, 0 }, { -10, 65 }, { -1, 57 }, { 6, 25 }, { 15, 15 }, { 19, 0 }
      };
      return interp( a, 6, deficit );
    }

    // Gathering gain: 9 at equal level, linearly reduced to 0 at +19 (estimated).
    inline double gatherNq( int deficit )
    {
      if( deficit >= 19 )
        return 0.0;
      return 9.0 * double( 19 - deficit ) / 19.0;
    }

    // Crafting raw gain: 33 at/below content level, then empirical anchors.
    inline double craftRaw( int deficit )
    {
      static const Anchor a[] = {
        { 0, 33 }, { 10, 23 }, { 15, 10 }, { 20, 1 }, { 30, 1 }, { 31, 0 }
      };
      return interp( a, 6, deficit );
    }
  }

  inline uint16_t gain( Activity source, unsigned gear, unsigned content,
             bool hq, unsigned melds, unsigned flat, unsigned party = 1 )
  {
    if( !gear || !content )
      return 0;
    const int deficit = static_cast< int >( gear ) - static_cast< int >( content );

    double base = 0.0;

    switch( source )
    {
      case Activity::Combat:
      {
        base = detail::combatNq( deficit );
        if( base == 0.0 )
          return 0; // zero before bonuses
        // Party factor: 100 / 75 / 65 / 62% for 1 / 2 / 3 / >=4 members.
        double pf = 1.00;
        if( party >= 4 )
          pf = 0.62;
        else if( party == 3 )
          pf = 0.65;
        else if( party == 2 )
          pf = 0.75;
        base *= pf;
        break;
      }
      case Activity::Gather:
        base = detail::gatherNq( std::max( 0, deficit ) );
        break;
      case Activity::Craft:
      {
        const double raw = detail::craftRaw( std::max( 0, deficit ) );
        if( raw == 0.0 )
          return 0; // zero before bonuses
        // Rescale to 10000-point scale; denominator measured at level 1
        // (3861) with +100 per level above it. Empirical approximation.
        const int64_t denom = 3861 + ( static_cast< int64_t >( gear ) - 1 ) * 100;
        base = ( raw + std::min( flat, 100u ) ) * 10000.0 / static_cast< double >( denom );
        break;
      }
    }

    if( base <= 0.0 )
      return 0; // zero before bonuses

    double value = source == Activity::Craft ? base : base + std::min( flat, 100u );
    if( hq )
      value *= 1.25;
    value *= 1.0 + 0.20 * std::min( melds, 5u ); // meld bonus, max 5 effective

    return static_cast< uint16_t >( std::lround( value ) );
  }
}
