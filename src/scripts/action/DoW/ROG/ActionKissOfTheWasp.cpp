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

class ActionKissOfTheWasp : public Sapphire::ScriptAPI::ActionScript
{
public:
  ActionKissOfTheWasp() : Sapphire::ScriptAPI::ActionScript( KissOfTheWasp )
  {
  }

  static constexpr auto Percentage = 5;
  static constexpr auto Flags = static_cast< int32_t >( Common::StatusEffectFlag::BuffCategory ) |
                                static_cast< int32_t >( Common::StatusEffectFlag::Permanent ) |
                                static_cast< int32_t >( Common::StatusEffectFlag::CanStatusOff );

  void onExecute( Sapphire::World::Action::Action& action ) override
  {
    auto pSource = action.getSourceChara();
    auto pActionBuilder = action.getActionResultBuilder();

    auto percentage = Percentage;
    if( Sapphire::World::Action::traitLevel( *pSource, Common::ClassJob::Rogue ) >= 36 )
      percentage += 15;

    if( pSource->hasStatusEffect( KissOfTheWaspStatus ) )
    {
      pSource->removeSingleStatusEffectById( KissOfTheWaspStatus );
      return;
    }
    else if( pSource->hasStatusEffect( KissOfTheViperStatus ) )
    {
      pSource->removeSingleStatusEffectById( KissOfTheViperStatus );
    }
    pActionBuilder->applyStatusEffectSelf( KissOfTheWaspStatus, 0, 0,
      {
        StatusModifier{ Common::ParamModifier::PhysicalDamagePercent, percentage }
      },
      Flags, false );
  }
};

EXPOSE_SCRIPT( ActionKissOfTheWasp );
