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

class ActionAwareness : public Sapphire::ScriptAPI::ActionScript
{
public:
  ActionAwareness() : Sapphire::ScriptAPI::ActionScript( Awareness )
  {
  }

  void onExecute( Sapphire::World::Action::Action& action ) override
  {
    const bool enhanced = traitLevel( *action.getSourceChara(), Common::ClassJob::Gladiator ) >= 44;
    constexpr auto flags = static_cast< uint32_t >( Common::StatusEffectFlag::BuffCategory ) |
                           static_cast< uint32_t >( Common::StatusEffectFlag::RemoveOnDeath );
    action.getActionResultBuilder()->applyStatusEffectSelf( AwarenessStatus, enhanced ? 25000 : 15000, 0,
      {}, flags, true );
  }
};

EXPOSE_SCRIPT( ActionAwareness );
