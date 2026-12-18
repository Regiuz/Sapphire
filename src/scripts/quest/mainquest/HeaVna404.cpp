#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Knight's Calling
class HeaVna404 : public ScriptAPI::QuestRoute
{
public:
  HeaVna404() : QuestRoute( 67176 )
  {
    step( 0, Trigger::Talk, 1012780, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1012778, { dialogue( 4 ) } );
    step( 2, Trigger::Talk, 1012212, { dialogue( 15 ) } );
    awaitDuty( 3 );
    step( 4, Trigger::Territory, 419, { dialogue( 19, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( 5, Trigger::Talk, 1012212, { dialogue( 21 ) } );
    step( 6, Trigger::Talk, 1013101, { dialogue( 23, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( SeqFinish, Trigger::Talk, 1013227, { rewards( 25 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna404 );
