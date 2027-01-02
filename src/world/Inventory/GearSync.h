#pragma once

#include <algorithm>
#include <iterator>
#include <Exd/ExdData.h>
#include <Service.h>
#include "Inventory/Item.h"

namespace Sapphire::World::GearSync
{
  // 3.3 has explicit InstanceContent.ItemLevelMax but no item cap in
  // ParamGrow. Use the ARR endgame tiers until HW leveling gear overtakes
  // them. Level 60 has no implicit cap in this client.
  inline uint16_t limit( uint8_t level, uint8_t sync, uint16_t duty, uint8_t slot )
  {
    if( !sync || level <= sync || sync >= 60 )
      return duty;
    uint16_t cap = sync;
    if( sync >= 50 )
    {
      const bool weapon = slot == 1 || slot == 2 || slot == 13;
      cap = weapon ? 135 : 130;
      if( sync >= 54 )
        cap = std::max< uint16_t >( cap, 133 + 3 * ( sync - 54 ) );
    }
    return duty ? std::min( cap, duty ) : cap;
  }

  // Read-only view. Keep the actual piece, quality, materia, item level and
  // attack delay intact for inventory, eligibility and subsequent syncs.
  class Piece
  {
    using Param = Common::BaseParam;
    Data::ExdData& exd;
    std::shared_ptr< Excel::ExcelStruct< Excel::Item > > row;
    std::shared_ptr< Excel::ExcelStruct< Excel::ItemLevel > > budget;
    bool hq;

    // 3.3 ARR armor used separate defense curves until HW leveling gear.
    // These are budgets fitted to the HQ/raid Item rows before applying
    // slot weights. Interpolate only between sampled tiers (Minimum IL).
    static int armorCap( int points, int slot, int role )
    {
      if( points > 1094 || ( role != 70 && role != 55 && role != 40 ) )
        return ( points * slot * role + 5000 ) / 10000;
      if( points < 683 ) // below i50
      {
        const int divisor = role == 70 ? 150 : role == 55 ? 200 : 300;
        return ( points * slot + divisor / 2 ) / divisor;
      }
      struct Tier { int points; int byRole[ 3 ]; };
      static constexpr Tier tiers[] = {
        // Tank budget, then budgets for the 70%, 55% and 40% roles.
        {  683, { 455, 342, 228 } }, // i50
        {  694, { 467, 353, 239 } }, // i55
        {  706, { 478, 364, 252 } }, // i60
        {  728, { 501, 386, 273 } }, // i70
        {  739, { 511, 398, 284 } }, // i80
        {  750, { 523, 409, 295 } }, // i90
        {  761, { 534, 420, 308 } }, // i100
        {  772, { 546, 431, 317 } }, // i110
        {  778, { 551, 437, 324 } }, // i115
        {  784, { 557, 443, 330 } }, // i120
        {  790, { 563, 449, 336 } }, // i125
        {  796, { 569, 454, 342 } }, // i130
        {  799, { 572, 457, 344 } }, // i133
        {  843, { 575, 461, 347 } }, // i136
        {  969, { 678, 533, 352 } }, // i139
        { 1094, { 766, 602, 354 } }, // i142
      };
      const auto index = role == 70 ? 0 : role == 55 ? 1 : 2;
      const Tier* lower = &tiers[ 0 ];
      for( const auto& upper : tiers )
      {
        if( points == upper.points )
          return ( upper.byRole[ index ] * slot + 50 ) / 100;
        if( points < upper.points )
        {
          const int width = upper.points - lower->points;
          const int weighted = lower->byRole[ index ] * ( upper.points - points ) +
                               upper.byRole[ index ] * ( points - lower->points );
          return ( weighted * slot + 50 * width ) / ( 100 * width );
        }
        lower = &upper;
      }
      return ( points * slot * role + 5000 ) / 10000;
    }

  public:
    Piece( const Item& item, uint8_t level, uint8_t sync, uint16_t duty ) :
      exd( Common::Service< Data::ExdData >::ref() ), hq( item.isHq() )
    {
      const auto cap = limit( level, sync, duty, item.getSlot() );
      if( cap && item.getItemLevel() > cap )
        budget = exd.getRow< Excel::ItemLevel >( cap );
      if( budget || hq )
        row = exd.getRow< Excel::Item >( item.getId() );
    }

    bool reduced() const { return budget != nullptr; }

    int value( Param param, int raw ) const
    {
      if( !row )
        return raw;
      const auto& item = row->data();
      const auto id = static_cast< uint8_t >( param );
      if( hq && item.SpecialBonus == 1 )
        for( size_t i = 0; i < std::size( item.SpecialBonusType ); ++i )
          if( item.SpecialBonusType[ i ] == id )
            raw += item.SpecialBonusValue[ i ];

      if( !budget || raw <= 0 || !id || id > std::size( budget->data().BaseParam ) )
        return raw;
      const auto rates = exd.getRow< Excel::BaseParam >( id );
      if( !rates || !item.Slot || item.Slot > std::size( rates->data().ItemParamRate ) ||
          item.Role >= std::size( rates->data().RoleRate ) )
        return raw;
      // Both ItemLevel and slot weights start at ID 1. Role is zero based.
      const int points = budget->data().BaseParam[ id - 1 ];
      const int slot = rates->data().ItemParamRate[ item.Slot - 1 ];
      const int role = rates->data().RoleRate[ item.Role ];
      if( !points || !slot || !role )
        return raw;
      const auto cap = param == Param::Defense || param == Param::MagicDefense ?
                       armorCap( points, slot, role ) : ( points * slot * role + 5000 ) / 10000;
      return std::min( raw, cap );
    }
  };
}
