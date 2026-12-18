#include "quest/QuestRoute.h"

using namespace Sapphire;

// Hitting the Cactpot
class SubGsc104 : public ScriptAPI::QuestRoute
{
public:
  SubGsc104() : QuestRoute( 66025 )
  {
    step( 0, Trigger::Talk, 1010446, { rewards( 0 ) } );
  }
};

EXPOSE_SCRIPT( SubGsc104 );
