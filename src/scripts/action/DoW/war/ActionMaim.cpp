#include "../JobAction.h"
#include <Action/Job/Warrior.h>

using namespace Sapphire::World::Action;

using ActionMaim = Sapphire::ScriptAPI::JobAction< Maim, Warrior >;

EXPOSE_SCRIPT( ActionMaim );
