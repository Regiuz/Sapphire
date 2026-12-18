#include "quest/QuestRoute.h"

using namespace Sapphire;

// Waiting for the Wind to Change
class HeaVna325 : public ScriptAPI::QuestRoute
{
public:
  HeaVna325() : QuestRoute( 67162 )
  {
    step( 0, Trigger::Talk, 1013202, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1012759, { dialogue( 5 ) } );
    step( 2, Trigger::Range, 5862327 ).count( Counter::AL, 2, 1 ).ambush( 1, { 5864462 } );
    step( 2, Trigger::Range, 5862328 ).count( Counter::AL, 2, 2 ).ambush( 2, { 5864463 } );
    step( SeqFinish, Trigger::Talk, 1012757, { dialogue( 20, HIDE_HOTBAR | CONDITION_CUTSCENE ), rewards( 21 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna325 );
