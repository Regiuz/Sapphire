#include <Script/NativeScriptApi.h>
#include <ScriptObject.h>
#include <Actor/Player.h>
#include <Action/CommonAction.h>
#include <Action/Action.h>
#include <StatusEffect/StatusEffect.h>
#include <Math/CalcStats.h>

using namespace Sapphire;
using namespace Sapphire::World::Action;

class ActionInnerBeast : public Sapphire::ScriptAPI::ActionScript
{
public:
  ActionInnerBeast() : Sapphire::ScriptAPI::ActionScript( 49 )
  {
  }

  static constexpr auto Potency = 300;

  void onExecute( Sapphire::World::Action::Action& action ) override
  {
    auto pPlayer = action.getSourceChara()->getAsPlayer();
    auto pSource = action.getSourceChara();
    auto pTarget = action.getHitChara();
    auto pActionBuilder = action.getActionResultBuilder();

    if( !pPlayer || !pActionBuilder || !pTarget )
      return;

    auto dmg = action.calcDamage( Potency );
    pActionBuilder->damage( pSource, pTarget, dmg.first, dmg.second );
    if( pTarget->getInvincibilityType() != Common::InvincibilityIgnoreDamage )
      pActionBuilder->heal( pTarget, pSource, std::min( dmg.first, pTarget->getHp() ), Common::CalcResultType::TypeRecoverHp, Common::ActionResultFlag::EffectOnSource );

    pActionBuilder->applyStatusEffectSelf( InnerBeast, 15000, 0, { StatusModifier{ Common::ParamModifier::DamageTakenPercent, -20 } } );
  }
};

EXPOSE_SCRIPT( ActionInnerBeast );
