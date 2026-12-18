#include "quest/QuestRoute.h"

using namespace Sapphire;

// Taint Misbehaving
class JobWhm501 : public ScriptAPI::QuestRoute
{
public:
  JobWhm501() : QuestRoute( 67255 )
  {
    step( 0, Trigger::Talk, 1006751, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1013606, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1006245, { dialogue( 5 ) } ).count( Counter::AL, 3, 1 );
    step( 2, Trigger::Talk, 1007092, { dialogue( 7 ) } ).count( Counter::AL, 3, 2 );
    step( 2, Trigger::Talk, 1002804, { dialogue( 9 ) } ).count( Counter::AL, 3, 3 );
    step( 3, Trigger::Range, 5889880 ).ambush( 1, { 5889881, 5889882 } );
    step( 4, Trigger::Talk, 1013605, { prompt( 25 ), dialogue( 26 ) } );
    step( 5, Trigger::Talk, 1013606, { dialogue( 28, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( 6, Trigger::Talk, 1013608, { dialogue( 32 ) } );
    step( SeqFinish, Trigger::Talk, 1013609, { rewards( 36 ) } );
  }
};

EXPOSE_SCRIPT( JobWhm501 );
