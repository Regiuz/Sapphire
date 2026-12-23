#include "quest/QuestRoute.h"

using namespace Sapphire;

// For Keep's Sake
class SubCts109 : public ScriptAPI::QuestRoute
{
public:
  SubCts109() : QuestRoute( 65966 )
  {
    step( 0, Trigger::Talk, 1005523, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1002755, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1007574, { dialogue( 5 ) } );
    awaitDuty( 3 );
    step( SeqFinish, Trigger::Talk, 1002755, { rewards( 9 ) } );
  }
};

EXPOSE_SCRIPT( SubCts109 );
