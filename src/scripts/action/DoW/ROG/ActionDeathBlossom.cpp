#include <Script/NativeScriptApi.h>
#include <ScriptObject.h>
#include <Actor/Chara.h>
#include <Action/CommonAction.h>
#include <Action/Action.h>
#include <StatusEffect/StatusEffect.h>
#include <Math/CalcStats.h>
#include <Actor/BNpc.h>
#include <Util/UtilMath.h>

using namespace Sapphire;
using namespace Sapphire::World::Action;

class ActionDeathBlossom : public Sapphire::ScriptAPI::ActionScript
{
public:
  ActionDeathBlossom() : Sapphire::ScriptAPI::ActionScript( DeathBlossom )
  {
  }

  void onExecute( Sapphire::World::Action::Action& action ) override
  {
    // Use the ordinary encounter filter and the caster's trait-adjusted potency.
    action.enableGenericHandler();
  }
};

EXPOSE_SCRIPT( ActionDeathBlossom );
