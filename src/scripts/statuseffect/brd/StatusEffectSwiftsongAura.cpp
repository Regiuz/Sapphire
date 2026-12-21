#include <Script/NativeScriptApi.h>
#include <ScriptObject.h>
#include <Actor/Player.h>
#include <Action/CommonAction.h>
#include <StatusEffect/StatusEffect.h>
#include <Util/UtilMath.h>

using namespace Sapphire;
using namespace Sapphire::World::Action;

class StatusEffectSwiftsongAura : public Sapphire::ScriptAPI::StatusEffectScript
{
public:
  StatusEffectSwiftsongAura() : Sapphire::ScriptAPI::StatusEffectScript( SwiftsongAura )
  {
  }

  static constexpr uint32_t Flags = static_cast< uint32_t >( Common::StatusEffectFlag::BuffCategory );

  void onTick( Entity::Chara& actor, Sapphire::StatusEffect::StatusEffect& effect ) override
  {
    if( !actor.isAlive() )
    {
      actor.removeSingleStatusEffectById( SwiftsongAura );
      return;
    }

    auto pPlayer = actor.getAsPlayer();
    if( !pPlayer )
      return;

    if( pPlayer->isInCombat() )
    {
      pPlayer->removeSingleStatusEffectById( SwiftsongAura );
      return;
    }

    if( pPlayer->getPartyId() == 0 )
      return;

    for( const auto& target : actor.getActionTargets( false ) )
    {
      auto ally = target->getAsPlayer();
      if( !ally || !ally->isAlive() || ally->isInCombat() || ally->getPartyId() != pPlayer->getPartyId() ||
          !actor.canResolveAction( *ally ) || Common::Util::distance( actor.getPos(), ally->getPos() ) > 20.f )
        continue;

      if( auto song = ally->getStatusEffectById( SwiftsongStatus ) )
        song->refresh( 5000 );
      else
        statusEffectMgr().applyStatusEffect( actor.getAsChara(), ally->getAsChara(), SwiftsongStatus, 5000, 20, {}, Flags, true );
    }
  }
};

EXPOSE_SCRIPT( StatusEffectSwiftsongAura );