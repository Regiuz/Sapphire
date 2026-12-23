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

class ActionFlash : public Sapphire::ScriptAPI::ActionScript
{
public:
  ActionFlash() : Sapphire::ScriptAPI::ActionScript( Flash )
  {
  }

  static constexpr auto Radius = 5;
  static constexpr auto Duration = 12;

  void onExecute( Sapphire::World::Action::Action& action ) override
  {
    auto pSource = action.getSourceChara();
    auto pActionBuilder = action.getActionResultBuilder();

    if( !pActionBuilder )
      return;

    const auto dmg = action.calcDamage( 600 );
    const bool enhanced = traitLevel( *pSource, Common::ClassJob::Gladiator ) >= 20;

    for( const auto& pActor : pSource->getInRangeActors() )
    {
      auto enemy = pActor->getAsBNpc();
      if( !enemy || !enemy->isAlive() || !pSource->isHostile( *enemy ) || !pSource->canResolveAction( *enemy ) ||
          Common::Util::distance( pSource->getPos(), enemy->getPos() ) > Radius )
        continue;

      if( enhanced )
      {
        Entity::CharaPtr target = enemy;
        pActionBuilder->applyStatusEffect( target, Blind, Duration * 1000, 0, true );
      }

      enemy->hateListUpdate( pSource, dmg.first );
    }
  }
};

EXPOSE_SCRIPT( ActionFlash );
