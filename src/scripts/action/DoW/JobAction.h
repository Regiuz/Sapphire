#pragma once

#include <Script/NativeScriptApi.h>
#include <ScriptObject.h>
#include <Actor/Player.h>
#include <Action/Action.h>
#include <Action/CommonAction.h>

namespace Sapphire::ScriptAPI
{
  // Use the ordinary action table for damage and statuses, then run the job's hit effect.
  template< World::Action::ActionSkill Skill, typename Job >
  class JobAction : public ActionScript
  {
  public:
    JobAction() : ActionScript( Skill )
    {
    }

    void onExecute( World::Action::Action& action ) override
    {
      action.enableGenericHandler();
    }

    void onAfterBuildEffect( World::Action::Action& action ) override
    {
      auto pPlayer = action.getSourceChara()->getAsPlayer();
      if( pPlayer && action.getHitChara() )
        Job::onAction( *pPlayer, action );
    }
  };
}// namespace Sapphire::ScriptAPI
