#pragma once

#include <Script/NativeScriptApi.h>
#include <ScriptObject.h>
#include <Actor/Player.h>
#include <Action/Action.h>
#include <Action/Resurrection.h>

namespace Sapphire::ScriptAPI
{
  template< uint16_t Spell >
  class ActionRevival : public ActionScript
  {
  public:
    ActionRevival() : ActionScript( Spell )
    {
    }

    bool canCast( const World::Action::Action& action ) const override
    {
      auto pSource = action.getSourceChara();
      auto pTarget = action.getTargetChara();
      return pSource->isPlayer() && pTarget && World::Action::Resurrection::getSpell( *pSource->getAsPlayer() ) == Spell &&
             World::Action::Resurrection::canTarget( *pSource, *pTarget );
    }

    void onExecute( World::Action::Action& action ) override
    {
      if( auto pTarget = action.getHitChara() )
        action.getActionResultBuilder()->revive( pTarget );
    }
  };
}// namespace Sapphire::ScriptAPI
