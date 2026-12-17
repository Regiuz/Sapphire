#include "../AmbushGroupQuest.h"

using namespace Sapphire;

// Hunger Is the Best Sauce
class GaiUsb603 : public ScriptAPI::AmbushGroupQuest
{
public:
  GaiUsb603() : AmbushGroupQuest( 66421, 1006375, 2002106, Trigger::Bait, { 4289816, 4289819 } )
  {
  }
};

EXPOSE_SCRIPT( GaiUsb603 );
