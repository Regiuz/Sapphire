#include "quest/QuestRoute.h"

using namespace Sapphire;

// Keeping the Flame Alive
class HeaVna203 : public ScriptAPI::QuestRoute
{
public:
  HeaVna203() : QuestRoute( 67137 )
  {
    step( 0, Trigger::Talk, 1013028, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1013028, { prompt( 8 ) } ).challenge( 106 );
    step( 2, Trigger::Territory, 145, { dialogue( 15, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( 3, Trigger::Talk, 1013071, { dialogue( 24 ) } );
    step( 4, Trigger::Talk, 1013031, { dialogue( 26, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( 5, Trigger::Territory, 212, { dialogue( 31 ) } );
    step( SeqFinish, Trigger::Talk, 1013038, { rewards( 34 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna203 );
