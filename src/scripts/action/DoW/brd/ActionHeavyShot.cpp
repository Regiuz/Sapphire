#include "../JobAction.h"
#include <Action/Job/Bard.h>

using namespace Sapphire::World::Action;

using ActionHeavyShot = Sapphire::ScriptAPI::JobAction< HeavyShot, Bard >;

EXPOSE_SCRIPT( ActionHeavyShot );
