#pragma once

#include <ForwardsZone.h>
#include <cstdint>

namespace Excel
{
  struct Quest;
}

namespace Sapphire::World::QuestRequirements
{
  bool meetsClassLevel( const Excel::Quest& quest, const Entity::Player& player );

  // Empty slots in the Excel arrays are padding. An empty set imposes no requirement.
  template< typename Ids, typename Predicate >
  bool matches( const Ids& ids, uint8_t operation, Predicate satisfied, bool empty = true )
  {
    if( operation != 1 && operation != 2 )
      return empty;

    const bool requireAll = operation == 1;
    bool found = false;
    for( const auto id : ids )
    {
      if( !id )
        continue;

      found = true;
      if( satisfied( id ) != requireAll )
        return !requireAll;
    }
    return found ? requireAll : empty;
  }
}// namespace Sapphire::World::QuestRequirements
