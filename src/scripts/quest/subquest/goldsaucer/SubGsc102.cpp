#include "quest/QuestRoute.h"

using namespace Sapphire;

// Triple Triad Trial
class SubGsc102 : public ScriptAPI::QuestRoute
{
public:
  SubGsc102() : QuestRoute( 65973 )
  {
    step( 0, Trigger::Talk, 1011060, { rewards( 0 ) } );
  }
};

EXPOSE_SCRIPT( SubGsc102 );
