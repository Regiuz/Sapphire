#include "../JobAction.h"
#include <Action/Job/Warrior.h>

using namespace Sapphire::World::Action;

using ActionSkullSunder = Sapphire::ScriptAPI::JobAction< SkullSunder, Warrior >;

EXPOSE_SCRIPT( ActionSkullSunder );
