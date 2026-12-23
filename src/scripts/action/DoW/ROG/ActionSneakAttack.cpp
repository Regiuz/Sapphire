#include <Script/NativeScriptApi.h>
#include <ScriptObject.h>
#include <Actor/Chara.h>
#include <Action/CommonAction.h>
#include <Action/Job/Traits.h>
#include <Action/Positionals.h>
#include <Action/Action.h>
#include <StatusEffect/StatusEffect.h>
#include <Math/CalcStats.h>
#include <Actor/BNpc.h>
#include <Util/UtilMath.h>

using namespace Sapphire;
using namespace Sapphire::World::Action;

class ActionSneakAttack : public Sapphire::ScriptAPI::ActionScript
{
public:
  ActionSneakAttack() : Sapphire::ScriptAPI::ActionScript( SneakAttack )
  {
  }

  void onExecute( Sapphire::World::Action::Action& action ) override
  {
    auto pSource = action.getSourceChara();
    auto pTarget = action.getHitChara();
    auto pActionBuilder = action.getActionResultBuilder();

    if( !pTarget ) return;
    auto potency = traitLevel( *pSource, Common::ClassJob::Rogue ) >= 32 ? 300 : 100;
    if( facingFrom( pTarget->getPos(), pTarget->getRot(), pSource->getPos() ) == Facing::Front )
      potency += 200;

    auto dmg = action.calcDamage( potency );

    pActionBuilder->damage( pSource, pTarget, dmg.first, dmg.second );
  }
};

EXPOSE_SCRIPT( ActionSneakAttack );
