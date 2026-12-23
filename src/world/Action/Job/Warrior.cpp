#include "Warrior.h"

#include <Action/CommonAction.h>
#include <algorithm>
#include <Util/Util.h>
#include <Action/Action.h>
#include <Actor/Player.h>
#include <StatusEffect/StatusEffect.h>

using namespace Sapphire;
using namespace Sapphire::World::Action;

namespace
{
  using Common::ParamModifier;
  constexpr uint32_t stackFlags = static_cast< uint32_t >( Common::StatusEffectFlag::BuffCategory ) |
                                  static_cast< uint32_t >( Common::StatusEffectFlag::RemoveOnDeath );

  uint16_t stacks( const Entity::Player& player, uint16_t first )
  {
    for( uint16_t n = 5; n; --n )
      if( player.getStatusEffectById( first + n - 1 ) )
        return n;
    return 0;
  }

  void grant( Entity::Player& player, Action& action, bool offensive, uint16_t n, uint32_t duration = 30000 )
  {
    if( !n || !duration )
      return;
    const auto first = offensive ? 730 : Wrath;
    const auto stat = offensive ? ParamModifier::CriticalHit : ParamModifier::ParryPercent;
    const auto id = first + n - 1;
    auto builder = action.getActionResultBuilder();
    const auto previous = stacks( player, first );
    if( previous )
    {
      auto old = player.getStatusEffectById( first + previous - 1 );
      builder->replaceStatusEffectSelf( old, id, duration, 0, { { stat, 2 * n } }, stackFlags );
    }
    else
      builder->applyStatusEffectSelf( id, duration, 0, { { stat, 2 * n } }, stackFlags, true );
  }
}

bool Warrior::toggle( Entity::Player& player, Action& action )
{
  const bool offensive = action.getId() == 3548;
  const auto next = offensive ? Deliverance : Defiance;
  const bool cancel = player.hasStatusEffect( next );
  const auto oldFirst = offensive ? Wrath : 730;
  const auto count = stacks( player, oldFirst );
  uint32_t remaining = 0;
  if( count && player.hasStatusEffect( offensive ? Defiance : Deliverance ) )
  {
    const auto old = player.getStatusEffectById( oldFirst + count - 1 );
    const auto end = old->getStartTimeMs() + old->getDuration();
    const auto now = Common::Util::getTimeMs();
    if( end > now )
      remaining = static_cast< uint32_t >( end - now );
  }
  player.removeStatusEffectById( { Unchained, Wrath, WrathII, WrathIII, WrathIV, Infuriated,
                                   730, 731, 732, 733, 734, Defiance, Deliverance } );
  if( !cancel )
    grant( player, action, offensive, count, remaining );
  return cancel;
}

void Warrior::onAction( Entity::Player& player, Action& action )
{
  if( player.getClass() != Common::ClassJob::Warrior || ( action.isComboAction() && !action.isCorrectCombo() ) )
    return;
  const bool offensive = player.hasStatusEffect( Deliverance );
  if( !offensive && !player.hasStatusEffect( Defiance ) )
    return;
  const auto current = stacks( player, offensive ? 730 : Wrath );
  const auto amount = action.getId() == 52 ? 5 : std::min( 5, current + 1 );
  grant( player, action, offensive, amount );
}
