#include "quest/QuestRoute.h"

using namespace Sapphire;

// Lord of the Hive
class HeaVna315 : public ScriptAPI::QuestRoute
{
public:
  HeaVna315() : QuestRoute( 67152 )
  {
    step( 0, Trigger::Talk, 1012638, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Territory, 462, { dialogue( 2, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( 1, Trigger::Talk, 1012638, { prompt( 10 ) } ).travel( 462, 5857232, true );
    step( 2, Trigger::Talk, 2005446, { prompt( 18 ) } ).travel( 462, 5857232, true );
    step( 2, Trigger::Range, 5857247, { dialogue( 6, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    awaitDuty( 3 );
    step( 4, Trigger::Territory, 398, { dialogue( 23, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( 5, Trigger::Talk, 1012656, { dialogue( 24 ) } );
    step( SeqFinish, Trigger::Talk, 1014544, { rewards( 27 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna315 );
