#include <Script/NativeScriptApi.h>
#include <ScriptObject.h>
#include <Actor/Chara.h>
#include <Action/CommonAction.h>
#include <Action/Job/Traits.h>
#include <Action/Action.h>
#include <StatusEffect/StatusEffect.h>
#include <Math/CalcStats.h>
#include <Actor/BNpc.h>
#include <Util/UtilMath.h>

using namespace Sapphire;
using namespace Sapphire::World::Action;

class ActionFightOrFlight : public Sapphire::ScriptAPI::ActionScript
{
public:
  ActionFightOrFlight() : Sapphire::ScriptAPI::ActionScript( FightOrFlight )
  {
  }

  void onExecute( Sapphire::World::Action::Action& action ) override
  {
    const bool enhanced = traitLevel( *action.getSourceChara(), Common::ClassJob::Gladiator ) >= 28;
    constexpr auto flags = static_cast< uint32_t >( Common::StatusEffectFlag::BuffCategory ) |
                           static_cast< uint32_t >( Common::StatusEffectFlag::RemoveOnDeath );
    action.getActionResultBuilder()->applyStatusEffectSelf( FightOrFlightStatus, enhanced ? 30000 : 20000, 0,
      { { Common::ParamModifier::PhysicalDamagePercent, 30 } }, flags, true );
  }
};

EXPOSE_SCRIPT( ActionFightOrFlight );
