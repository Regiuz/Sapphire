#include "quest/QuestRoute.h"

using namespace Sapphire;

// Moglin's Judgment
class HeaVna322 : public ScriptAPI::QuestRoute
{
public:
  HeaVna322() : QuestRoute( 67159 )
  {
    step( 0, Trigger::Talk, 1012077, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1013586, { dialogue( 2 ) } ).count( Counter::AL, 5, 1 );
    step( 1, Trigger::Talk, 1013587, { dialogue( 3 ) } ).count( Counter::AL, 5, 2 );
    step( 1, Trigger::Talk, 1013588, { dialogue( 4 ) } ).count( Counter::AL, 5, 3 );
    step( 1, Trigger::Talk, 1013589, { dialogue( 5 ) } ).count( Counter::AL, 5, 4 );
    step( 1, Trigger::Talk, 1013590, { dialogue( 6 ) } ).count( Counter::AL, 5, 5 );
    step( 2, Trigger::Talk, 1012077, { dialogue( 9 ) } );
    step( SeqFinish, Trigger::Talk, 1012078, { dialogue( 10, HIDE_HOTBAR | CONDITION_CUTSCENE ), rewards( 11 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna322 );
