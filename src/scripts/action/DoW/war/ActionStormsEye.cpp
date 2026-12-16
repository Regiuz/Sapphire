#include "../JobAction.h"
#include <Action/Job/Warrior.h>

using namespace Sapphire::World::Action;

using ActionStormsEye = Sapphire::ScriptAPI::JobAction< StormsEye, Warrior >;

EXPOSE_SCRIPT( ActionStormsEye );
