#include <Script/NativeScriptApi.h>
#include <ScriptObject.h>
#include <Actor/Chara.h>
#include <Action/CommonAction.h>
#include <Action/Action.h>
#include <StatusEffect/StatusEffect.h>
#include <Actor/Player.h>
#include <Util/UtilMath.h>

using namespace Sapphire;
using namespace Sapphire::World::Action;

class ActionProtect : public Sapphire::ScriptAPI::ActionScript
{
public:
  ActionProtect() : Sapphire::ScriptAPI::ActionScript( Protect )
  {
  }

  static constexpr auto Duration = 1800;
  static constexpr uint32_t Flags = static_cast< uint32_t >( Common::StatusEffectFlag::BuffCategory ) |
                                    static_cast< uint32_t >( Common::StatusEffectFlag::RemoveOnDeath );

  void onExecute( Sapphire::World::Action::Action& action ) override
  {
    auto pSource = action.getSourceChara();
    auto pActionBuilder = action.getActionResultBuilder();
    if( !pActionBuilder )
      return;

    const auto radius = action.getActionData()->data().EffectRange;
    auto pCaster = pSource->getAsPlayer();
    auto& targets = action.getHitCharas();
    targets.clear();
    for( const auto& pActor : pSource->getActionTargets( true ) )
    {
      auto pTarget = pActor->getAsChara();
      if( !pTarget || !pTarget->isAlive() || !pSource->canResolveAction( *pTarget ) ||
          !pTarget->isFriendly( *pSource ) ||
          Common::Util::distance( pSource->getPos(), pTarget->getPos() ) > radius )
        continue;

      if( pCaster && pTarget != pSource )
      {
        auto pMember = pTarget->getAsPlayer();
        if( !pMember || !pCaster->getPartyId() || pCaster->getPartyId() != pMember->getPartyId() )
          continue;
      }

      targets.push_back( pTarget );
      static const std::vector< StatusModifier > modifiers{
        { Common::ParamModifier::DefensePercent, 15 },
        { Common::ParamModifier::MagicDefensePercent, 15 }
      };
      if( auto existing = pTarget->getStatusEffectById( ProtectCnjStatus ) )
        pActionBuilder->replaceStatusEffect( existing, pTarget, ProtectCnjStatus, Duration * 1000, 0, modifiers, Flags );
      else
        pActionBuilder->applyStatusEffect( pTarget, ProtectCnjStatus, Duration * 1000, 0, modifiers, Flags, false, true );
    }
  }
};

EXPOSE_SCRIPT( ActionProtect );