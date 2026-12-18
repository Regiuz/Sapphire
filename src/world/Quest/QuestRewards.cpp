#include "QuestRewards.h"

#include <Exd/ExdData.h>
#include <Service.h>

namespace Sapphire::World::QuestRewards
{
  std::vector< Common::UnlockEntry > getUnlocks( const Excel::QuestRewardStruct& reward )
  {
    auto& exd = Common::Service< Data::ExdData >::ref();
    std::vector< Common::UnlockEntry > unlocks;
    const auto add = [ & ]( uint32_t id ) {
      // Later actions can reference a full quest event ID instead of an unlock bit.
      if( id && id < Common::ARRSIZE_UNLOCKS * 8 )
        unlocks.push_back( static_cast< Common::UnlockEntry >( id ) );
    };

    // In the 3.3 Quest sheet the first System column references Action, while
    // the last contains a direct unlock (e.g. the challenge log).
    if( reward.System[ 0 ] )
    {
      auto pAction = exd.getRow< Excel::Action >( reward.System[ 0 ] );
      if( pAction )
        add( pAction->data().Reward );
    }
    add( reward.System[ 2 ] );
    for( auto id : reward.GeneralAction )
    {
      if( !id )
        continue;

      auto pAction = exd.getRow< Excel::GeneralAction >( id );
      if( pAction )
        add( pAction->data().Reward );
    }
    return unlocks;
  }
}// namespace Sapphire::World::QuestRewards
