#include "quest/QuestRoute.h"

using namespace Sapphire;

// An Allied Perspective
class GaiUse606 : public ScriptAPI::QuestRoute
{
public:
  GaiUse606() : QuestRoute( 65954 )
  {
    step( 0, Trigger::Talk, 1010961, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1009057, { dialogue( 3, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( 2, Trigger::Talk, 1009057, { dialogue( 6 ) } );
    step( 3, Trigger::Talk, 1006454, { dialogue( 8 ) } );
    step( 4, Trigger::Range, 5607357 ).ambush( 1, { 5607264, 5607265, 5607266, 5607269, 5607271, 5607272 } );
    step( 5, Trigger::Range, 5607356 ).ambush( 1, { 5607212, 5607213, 5607214, 5607215, 5607216, 5607217 } );
    step( SeqFinish, Trigger::Talk, 1006454, { rewards( 52 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse606 );
