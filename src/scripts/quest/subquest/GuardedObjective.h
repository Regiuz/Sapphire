#pragma once

#include <array>
#include "FieldQuest.h"

namespace Sapphire::ScriptAPI
{
  // Remember each individual defeat across retries, even for enemies sharing a base id.
  class GuardedObjective : public FieldQuest
  {
  public:
    using FieldQuest::FieldQuest;

  protected:
    template< size_t N >
    void summon( World::Quest& quest, Entity::Player& player, const std::array< uint32_t, N >& layouts, uint8_t offset = 0 )
    {
      for( uint8_t i = 0; i < N; ++i )
      {
        if( !quest.getBitFlag16( offset + i + 1 ) )
          spawnEnemy( player, layouts[ i ] );
      }
    }

    template< size_t N >
    bool credit( World::Quest& quest, Entity::Player& player, Entity::BNpc& enemy,
                 const std::array< uint32_t, N >& layouts, uint8_t offset = 0 )
    {
      if( enemy.getTriggerOwnerId() != player.getId() )
        return false;

      for( uint8_t i = 0; i < N; ++i )
      {
        const auto bit = static_cast< uint8_t >( offset + i + 1 );
        if( enemy.getLayoutId() == layouts[ i ] && !quest.getBitFlag16( bit ) )
        {
          quest.setBitFlag16( bit, true );
          return true;
        }
      }
      return false;
    }
  };
}
