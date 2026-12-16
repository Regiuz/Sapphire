#include "../JobAction.h"
#include <Action/Job/Warrior.h>

using namespace Sapphire::World::Action;

using ActionButchersBlock = Sapphire::ScriptAPI::JobAction< ButchersBlock, Warrior >;

EXPOSE_SCRIPT( ActionButchersBlock );
