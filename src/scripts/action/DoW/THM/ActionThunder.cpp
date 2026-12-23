#include <ScriptObject.h>
#include <Action/CommonAction.h>
#include <Action/Action.h>
#include <Actor/Player.h>
#include <Action/Job/THM/AstralUmbral.h>


using namespace Sapphire;
using namespace Sapphire::World::Action;

class ActionThunder : public Sapphire::ScriptAPI::ActionScript
{
public:
  ActionThunder() : Sapphire::ScriptAPI::ActionScript( ActionSkill::Thunder )
  {
  }
  
  void onExecute( Sapphire::World::Action::Action& action ) override
  {
    // All ranks use the cast's table potency, including the Thundercloud bonus.
    action.enableGenericHandler();
  }
};

EXPOSE_SCRIPT( ActionThunder );
