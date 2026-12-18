#include "quest/QuestRoute.h"

using namespace Sapphire;

// Lost in the Lifestream
class HeaVna603 : public ScriptAPI::QuestRoute
{
public:
  HeaVna603() : QuestRoute( 67188 )
  {
    step( 0, Trigger::Talk, 1012394, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1000460, { prompt( 5 ) } ).travel( 205, 3877982, true );
    step( 1, Trigger::Talk, 1003027, { dialogue( 4, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( 2, Trigger::Talk, 1012396, { dialogue( 8 ) } );
    step( 3, Trigger::Talk, 1006756, { dialogue( 13, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( SeqFinish, Trigger::Talk, 1012398, { rewards( 15 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna603 );
