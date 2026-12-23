#include "quest/QuestRoute.h"

using namespace Sapphire;

// Blood for Stone
class SubCts106 : public ScriptAPI::QuestRoute
{
public:
  SubCts106() : QuestRoute( 67061 )
  {
    step( 0, Trigger::Talk, 1006977, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006444, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1006490, { dialogue( 4 ) } );
    awaitDuty( 3 );
    step( SeqFinish, Trigger::Talk, 1006444, { rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( SubCts106 );
