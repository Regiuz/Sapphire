#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Girl with the Dragon Tissue
class JobWhm540 : public ScriptAPI::QuestRoute
{
public:
  JobWhm540() : QuestRoute( 67257 )
  {
    step( 0, Trigger::Talk, 1013610, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1013613, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1011232, { dialogue( 3 ) } ).count( Counter::AL, 2, 1 );
    step( 2, Trigger::Talk, 1011237, { dialogue( 5 ) } ).count( Counter::AL, 2, 2 );
    step( 3, Trigger::Talk, 1013614, { dialogue( 9 ) } );
    step( 4, Trigger::Talk, 1013617, { dialogue( 12 ) } );
    step( 5, Trigger::Talk, 2005855 ).interact( 43 ).ambush( 1, { 5890127, 5890128 } ).guardedBy( 5890131 );
    step( 6, Trigger::Talk, 1013618, { dialogue( 22 ) } );
    step( SeqFinish, Trigger::Talk, 1013614, { rewards( 23 ) } );
  }
};

EXPOSE_SCRIPT( JobWhm540 );
