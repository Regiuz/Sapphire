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
#include "Manager/PlayerMgr.h"

using namespace Sapphire;
using namespace Sapphire::World::Action;

class ActionJugulate : public Sapphire::ScriptAPI::ActionScript
{
public:
  ActionJugulate() : Sapphire::ScriptAPI::ActionScript( 2256 )
  {
  }

  static constexpr auto Potency = 80;

  void onExecute( Sapphire::World::Action::Action& action ) override
  {
    auto pSource = action.getSourceChara();
    auto pTarget = action.getHitChara();
    auto pActionBuilder = action.getActionResultBuilder();

    if( !pTarget || !pActionBuilder )
      return;
    const auto dmg = action.calcDamage( Potency );
    pActionBuilder->damage( pSource, pTarget, dmg.first, dmg.second );
    const bool stun = traitLevel( *pSource, Common::ClassJob::Rogue ) >= 36 && pSource->hasStatusEffect( KissOfTheWaspStatus );
    pActionBuilder->applyStatusEffect( pTarget, stun ? 2 : 7, stun ? 2000 : 1000, 0, {}, stun ? 33218 : 34, false, true );
  }
};

EXPOSE_SCRIPT( ActionJugulate );
