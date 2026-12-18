#include "quest/QuestRoute.h"

using namespace Sapphire;

// When the Cold Sets In
class GaiUse318 : public ScriptAPI::QuestRoute
{
public:
  GaiUse318() : QuestRoute( 66995 )
  {
    step( 0, Trigger::Talk, 1006384, { prompt( 0 ), dialogue( 1, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( 1, Trigger::Talk, 1006444, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1009081 );
    step( 3, Trigger::Range, 4867918 ).ambush( 1, { 4867904, 4867905 } );
    step( 4, Trigger::Talk, 1009087, { dialogue( 19, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( 5, Trigger::Talk, 1009087, { dialogue( 28 ) } );
    step( 6, Trigger::Talk, 1006444, { dialogue( 39 ) } );
    step( 7, Trigger::Talk, 1006384, { dialogue( 49, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( SeqFinish, Trigger::Talk, 1006530, { rewards( 51 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse318 );
