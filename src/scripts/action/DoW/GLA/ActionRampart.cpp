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

class ActionRampart : public Sapphire::ScriptAPI::ActionScript
{
public:
  ActionRampart() : Sapphire::ScriptAPI::ActionScript( Rampart )
  {
  }

  void onExecute( Sapphire::World::Action::Action& action ) override
  {
    const bool enhanced = traitLevel( *action.getSourceChara(), Common::ClassJob::Gladiator ) >= 14;
    constexpr auto flags = static_cast< uint32_t >( Common::StatusEffectFlag::BuffCategory ) |
                           static_cast< uint32_t >( Common::StatusEffectFlag::RemoveOnDeath );
    action.getActionResultBuilder()->applyStatusEffectSelf( RampartStatus, 20000, 0,
      { { Common::ParamModifier::DamageTakenPercent, enhanced ? -20 : -10 } }, flags, true );
  }
};

EXPOSE_SCRIPT( ActionRampart );
