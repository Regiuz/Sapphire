#include "quest/QuestRoute.h"

using namespace Sapphire;

// A General Summons
class HeaVna329 : public ScriptAPI::QuestRoute
{
public:
  HeaVna329() : QuestRoute( 67166 )
  {
    step( 0, Trigger::Talk, 1012721, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Territory, 212, { dialogue( 3, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( 2, Trigger::Talk, 1013154, { dialogue( 4 ) } );
    step( 3, Trigger::Talk, 1002014, { dialogue( 9 ) } ).count( Counter::AL, 3, 1 );
    step( 3, Trigger::Talk, 1002030, { dialogue( 11 ) } ).count( Counter::AL, 3, 2 );
    step( 3, Trigger::Talk, 1002047, { dialogue( 13 ) } ).count( Counter::AL, 3, 3 );
    step( 4, Trigger::Talk, 1013392, { dialogue( 23, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( SeqFinish, Trigger::Talk, 1012729, { rewards( 32 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna329 );
