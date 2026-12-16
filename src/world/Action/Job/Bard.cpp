#include "Bard.h"

#include <Action/CommonAction.h>
#include <Action/Action.h>
#include <Actor/Player.h>
#include <StatusEffect/StatusEffect.h>
#include <Random/RNGMgr.h>

using namespace Sapphire;
using namespace Sapphire::World::Action;

void Bard::onAction( Entity::Player& player, Action& action )
{
  if( player.getClass() != Common::ClassJob::Archer && player.getClass() != Common::ClassJob::Bard )
    return;

  auto& rngMgr = Common::Service< Common::Random::RNGMgr >::ref();
  if( player.getEffectiveLevel() < 8 || rngMgr.getRandGenerator< int >( 1, 100 ).next() > 20 )
    return;

  constexpr auto flags = static_cast< uint32_t >( Common::StatusEffectFlag::BuffCategory ) |
                         static_cast< uint32_t >( Common::StatusEffectFlag::CanStatusOff );
  action.getActionResultBuilder()->applyStatusEffectSelf( StraightShotReady, 10000, 0, {}, flags, true );
}
