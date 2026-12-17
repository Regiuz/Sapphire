#include <Script/NativeScriptApi.h>
#include <ScriptObject.h>
#include <Actor/Chara.h>
#include <Action/Action.h>
#include <Action/ActionResultBuilder.h>

using namespace Sapphire;
using namespace Sapphire::World::Action;

class ActionKeenFlurry : public Sapphire::ScriptAPI::ActionScript
{
public:
  ActionKeenFlurry() : Sapphire::ScriptAPI::ActionScript( 77 )
  {
  }

  void onExecute( World::Action::Action& action ) override
  {
    auto pSource = action.getSourceChara();
    const auto job = pSource->getClass();
    const bool enhanced = ( job == Common::ClassJob::Lancer || job == Common::ClassJob::Dragoon ) &&
                          pSource->getEffectiveLevel() >= 20;
    action.getActionResultBuilder()->applyStatusEffectSelf( 114, 20000, 0,
      { StatusModifier{ Common::ParamModifier::ParryPercent, enhanced ? 80 : 40 } },
      static_cast< uint32_t >( Common::StatusEffectFlag::BuffCategory ), true );
  }
};

EXPOSE_SCRIPT( ActionKeenFlurry );
