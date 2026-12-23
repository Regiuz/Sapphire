#include <Script/NativeScriptApi.h>
#include <ScriptObject.h>
#include <Actor/Player.h>
#include <Action/Action.h>
#include <Action/CommonAction.h>

using namespace Sapphire;
using namespace Sapphire::World::Action;

class ActionTeleport : public Sapphire::ScriptAPI::ActionScript
{
public:
  ActionTeleport() : Sapphire::ScriptAPI::ActionScript( Teleport )
  {
  }

  void onExecute( Sapphire::World::Action::Action& action ) override
  {
    auto pPlayer = action.getSourceChara()->getAsPlayer();

    if( !pPlayer )
      return;

    if( !warpMgr().executeTeleportQuery( *pPlayer ) )
      action.interrupt();
  }

  void onInterrupt( Sapphire::World::Action::Action& action ) override
  {
    if( auto player = action.getSourceChara()->getAsPlayer() )
      player->clearTeleportQuery();
  }
};

EXPOSE_SCRIPT( ActionTeleport );