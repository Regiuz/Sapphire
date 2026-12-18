#include "quest/QuestRoute.h"

using namespace Sapphire;

// All Things in Time
class GaiUse104 : public ScriptAPI::QuestRoute
{
public:
  GaiUse104() : QuestRoute( 66714 )
  {
    step( 0, Trigger::Talk, 1007739, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 383 ).when( 642 ).count( Counter::AL, 3 );
    step( 2, Trigger::Talk, 2002842 ).interact( 17 );
    step( 3, Trigger::Talk, 2002843 ).interact( 13 ).ambush( 1, { 4504670 } );
    step( 4, Trigger::Talk, 1007739, { prompt( 15 ), dialogue( 16 ) } );
    step( SeqFinish, Trigger::Talk, 1006693, { dialogue( 18, HIDE_HOTBAR | CONDITION_CUTSCENE ), rewards( 19 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse104 );
