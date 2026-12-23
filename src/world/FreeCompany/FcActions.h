#pragma once

#include "FreeCompany.h"
#include <cstdint>
#include <cstddef>

namespace Sapphire::World::FcActions
{
  inline bool buy( FreeCompany& fc, uint32_t id, uint32_t price, uint8_t needRank, uint8_t stockLimit )
  {
    if( id == 0 || price == 0 || needRank == 0 )
      return false;
    if( fc.getRank() < needRank )
      return false;
    if( fc.getCredit() < price )
      return false;

    auto& stock = fc.getActionStockArr();
    size_t used = 0;
    for( auto entry : stock )
    {
      if( entry != 0 )
        ++used;
    }
    if( used >= stockLimit )
      return false;

    for( auto& entry : stock )
    {
      if( entry == 0 )
      {
        entry = id;
        fc.setCredit( fc.getCredit() - price );
        return true;
      }
    }
    return false;
  }

  inline bool cancel( FreeCompany& fc, size_t slot )
  {
    auto& active = fc.getActiveActionIdArr();
    if( slot >= active.size() || active[ slot ] == 0 )
      return false;
    auto& expiry = fc.getActiveActionTimeLeftArr();
    for( size_t i = slot; i + 1 < active.size(); ++i )
    {
      active[ i ] = active[ i + 1 ];
      expiry[ i ] = expiry[ i + 1 ];
    }
    active.back() = 0;
    expiry.back() = 0;
    return true;
  }

  inline bool discard( FreeCompany& fc, size_t slot )
  {
    auto& stock = fc.getActionStockArr();
    if( slot >= stock.size() || stock[ slot ] == 0 )
      return false;
    for( size_t i = slot; i + 1 < stock.size(); ++i )
      stock[ i ] = stock[ i + 1 ];
    stock.back() = 0;
    return true;
  }

  inline bool activate( FreeCompany& fc, size_t stockSlot, uint8_t activeLimit, uint32_t now )
  {
    auto& stock = fc.getActionStockArr();
    if( stockSlot >= stock.size() || stock[ stockSlot ] == 0 )
      return false;

    const auto id = static_cast< uint32_t >( stock[ stockSlot ] );
    const auto family = static_cast< uint32_t >( ( ( id - 1 ) % 30 ) + 1 );

    auto& active = fc.getActiveActionIdArr();
    size_t freeSlot = active.size();
    for( size_t i = 0; i < active.size() && i < activeLimit; ++i )
    {
      if( active[ i ] == 0 )
      {
        if( freeSlot == active.size() )
          freeSlot = i;
      }
      else if( static_cast< uint32_t >( ( ( active[ i ] - 1 ) % 30 ) + 1 ) == family )
      {
        return false;
      }
    }

    if( freeSlot == active.size() || !discard( fc, stockSlot ) )
      return false;

    active[ freeSlot ] = id;
    fc.getActiveActionTimeLeftArr()[ freeSlot ] = static_cast< uint64_t >( now ) + 24u * 3600u;
    return true;
  }

  inline bool expire( FreeCompany& fc, uint32_t now )
  {
    auto& active = fc.getActiveActionIdArr();
    auto& timeLeft = fc.getActiveActionTimeLeftArr();

    bool changed = false;
    for( size_t i = 0; i < active.size(); )
    {
      if( active[ i ] != 0 && timeLeft[ i ] <= now )
      {
        if( !cancel( fc, i ) )
          return false;
        changed = true;
      }
      else
      {
        ++i;
      }
    }
    return changed;
  }
}
