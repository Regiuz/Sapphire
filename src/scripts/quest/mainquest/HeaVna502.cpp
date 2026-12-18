#include "quest/QuestRoute.h"

using namespace Sapphire;

// Into the Blue
class HeaVna502 : public ScriptAPI::QuestRoute
{
public:
  HeaVna502() : QuestRoute( 67179 )
  {
    step( 0, Trigger::Talk, 1013385, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1013077, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1013125, { prompt( 6 ) } ).travel( 401, 5858487 );
    step( 3, Trigger::Territory, 401, { dialogue( 14, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( 3, Trigger::Talk, 1013125, { prompt( 15 ) } ).travel( 401, 5858487, true );
    step( SeqFinish, Trigger::Talk, 1013085, { rewards( 22 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna502 );
