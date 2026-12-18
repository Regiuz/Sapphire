#include <Action/Action.h>
#include <Actor/Player.h>
#include <Manager/TerritoryMgr.h>
#include <Script/NativeScriptApi.h>
#include <ScriptObject.h>
#include <Territory/Dungeon.h>
#include <Territory/InstanceContent.h>

using namespace Sapphire;

class ActionMortalRay : public ScriptAPI::ActionScript
{
public:
  ActionMortalRay() : ActionScript( 934 ) {}

  void onExecute( World::Action::Action& action ) override
  {
    auto caster = action.getSourceChara();
    auto zone = Common::Service< World::Manager::TerritoryMgr >::ref().getTerritoryByGuId( caster->getTerritoryId() );
    if( auto instance = zone ? zone->getAsInstanceContent() : nullptr )
      for( const auto& target : action.getHitCharas() )
        instance->getDungeon().applyDoom( caster, target );
  }
};

EXPOSE_SCRIPT( ActionMortalRay );
