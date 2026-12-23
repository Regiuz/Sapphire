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

class ActionMug : public Sapphire::ScriptAPI::ActionScript
{
public:
  ActionMug() : Sapphire::ScriptAPI::ActionScript( 2248 )
  {
  }

  static constexpr auto Potency = 140;

  void onExecute( Sapphire::World::Action::Action& action ) override
  {
    auto pSource = action.getSourceChara();
    auto pTarget = action.getHitChara();
    auto pActionBuilder = action.getActionResultBuilder();

    if( !pTarget || !pActionBuilder )
      return;
    const auto dmg = action.calcDamage( Potency );
    pActionBuilder->damage( pSource, pTarget, dmg.first, dmg.second );
    if( !dmg.first || pTarget->getInvincibilityType() == Common::InvincibilityIgnoreDamage ) return;
    if( traitLevel( *pSource, Common::ClassJob::Rogue ) >= 40 && pSource->hasStatusEffect( KissOfTheViperStatus ) )
      pActionBuilder->heal( pTarget, pSource, std::min( dmg.first, pTarget->getHp() ) / 2,
                            Common::TypeRecoverHp, Common::ActionResultFlag::EffectOnSource );
    else if( auto enemy = pTarget->getAsBNpc() )
      enemy->markMugged();
  }
};

EXPOSE_SCRIPT( ActionMug );
