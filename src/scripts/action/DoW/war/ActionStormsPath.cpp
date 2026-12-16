#include "../JobAction.h"
#include <Action/Job/Warrior.h>

using namespace Sapphire::World::Action;

using ActionStormsPath = Sapphire::ScriptAPI::JobAction< StormsPath, Warrior >;

EXPOSE_SCRIPT( ActionStormsPath );
