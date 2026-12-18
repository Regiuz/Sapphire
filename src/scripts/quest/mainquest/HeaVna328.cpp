#include "quest/QuestRoute.h"

using namespace Sapphire;

// New Winds, Old Friends
class HeaVna328 : public ScriptAPI::QuestRoute
{
public:
  HeaVna328() : QuestRoute( 67165 )
  {
    step( 0, Trigger::Talk, 1012698, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1012720, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1012583, { dialogue( 5 ) } );
    step( 3, Trigger::Talk, 1012709, { dialogue( 8 ) } );
    step( SeqFinish, Trigger::Talk, 1012714, { dialogue( 14, HIDE_HOTBAR | CONDITION_CUTSCENE ), rewards( 15 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna328 );
