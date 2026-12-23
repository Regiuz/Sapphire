#include "BardSong.h"
#include <Action/Action.h>
#include <Action/CommonAction.h>
#include <Actor/BNpc.h>
#include <Actor/Player.h>
#include <Script/NativeScriptApi.h>
#include <ScriptObject.h>
#include <StatusEffect/StatusEffect.h>
#include <Math/CalcStats.h>


using namespace Sapphire;
using namespace Sapphire::World::Action;

class StatusEffectMagesBallad : public Sapphire::ScriptAPI::StatusEffectScript
{
public:
  StatusEffectMagesBallad() : Sapphire::ScriptAPI::StatusEffectScript( MagesBalladStatus )
  {
  }

  void onTick( Entity::Chara& actor, Sapphire::StatusEffect::StatusEffect& effect ) override
  {
    if( !hearingSong( actor, effect, MagesBalladAura ) )
      return actor.removeSingleStatusEffectById( MagesBalladStatus );
    auto pSource = effect.getSrcActor();
    auto mpGained = Math::CalcStats::calcMpRefresh( effect.getParam(), pSource->getEffectiveLevel() );

    if( !actor.hasStatusEffect( 751 ) )
      actor.setMp( actor.getMp() + mpGained );
  }
};

EXPOSE_SCRIPT( StatusEffectMagesBallad );
