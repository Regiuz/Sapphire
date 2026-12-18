#include "quest/QuestRoute.h"

using namespace Sapphire;

// Mountaintop Diplomacy
class HeaVna318 : public ScriptAPI::QuestRoute
{
public:
  HeaVna318() : QuestRoute( 67155 )
  {
    step( 0, Trigger::Talk, 1012664, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1012846, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1000460, { prompt( 4 ), dialogue( 5, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( 3, Trigger::Talk, 1012846, { dialogue( 8 ) } );
    step( 4, Trigger::Talk, 1012667, { dialogue( 12, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( SeqFinish, Trigger::Talk, 1012077, { rewards( 15 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna318 );
