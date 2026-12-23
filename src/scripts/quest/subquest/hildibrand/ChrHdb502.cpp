#include "quest/QuestRoute.h"

using namespace Sapphire;

// Sibling Strife
class ChrHdb502 : public ScriptAPI::QuestRoute
{
public:
  ChrHdb502() : QuestRoute( 66027 )
  {
    step( 0, Trigger::Talk, 1011677, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1003897, { dialogue( 6 ) } ).count( Counter::AL, 4, 1 );
    step( 1, Trigger::Talk, 1001294, { dialogue( 8 ) } ).count( Counter::AL, 4, 2 );
    step( 1, Trigger::Talk, 1001708, { dialogue( 10 ) } ).count( Counter::AL, 4, 3 );
    step( 1, Trigger::Talk, 1011681, { dialogue( 12 ) } ).count( Counter::AL, 4, 4 );
    step( 2, Trigger::Talk, 1011682, { dialogue( 20, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 3, Trigger::Talk, 1011683, { dialogue( 25, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 4, Trigger::Range, 5697119, { dialogue( 34 ) } );
    step( SeqFinish, Trigger::Talk, 1011675, { dialogue( 38 ), rewards( 39, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( ChrHdb502 );
