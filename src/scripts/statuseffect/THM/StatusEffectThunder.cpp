#include <ScriptObject.h>
#include <Action/CommonAction.h>
#include <StatusEffect/StatusEffect.h>
#include <Actor/Player.h>
#include <Math/CalcStats.h>
#include <Action/Job/Traits.h>
#include <Random/RNGMgr.h>
#include <Manager/StatusEffectMgr.h>

using namespace Sapphire;
using namespace Sapphire::World::Action;
template< uint16_t Id >
class ThunderTick : public Sapphire::ScriptAPI::StatusEffectScript
{
public:
  ThunderTick() : Sapphire::ScriptAPI::StatusEffectScript( Id )
  {
  }

  static constexpr uint32_t Potency = 40;

  void onTick( Sapphire::Entity::Chara& actor, Sapphire::StatusEffect::StatusEffect& effect ) override
  {
    if( !actor.isAlive() )
      return;

    auto pSource = effect.getSrcActor();
    if( !pSource || pSource->getTerritoryId() != actor.getTerritoryId() || !pSource->canResolveAction( actor ) )
      return;
    statusEffectMgr().applyTick( pSource, actor.getAsChara(), Common::ParamModifier::TickDamage, Potency );
    if( pSource->isAlive() && traitLevel( *pSource, Common::ClassJob::Thaumaturge ) >= 28 &&
        Common::Service< Common::Random::RNGMgr >::ref().getRandGenerator< int >( 1, 100 ).next() <= 10 )
      statusEffectMgr().applyStatusEffectSelf( pSource, ThundercloudStatus, 12000, 0, {}, 32769, true );
  }
};

using StatusEffectThunder = ThunderTick< ThunderStatus >;
using StatusEffectThunderII = ThunderTick< ThunderIIStatus >;
using StatusEffectThunderIII = ThunderTick< ThunderIIIStatus >;
EXPOSE_SCRIPT( StatusEffectThunder );
EXPOSE_SCRIPT( StatusEffectThunderII );
EXPOSE_SCRIPT( StatusEffectThunderIII );
