#include "quest/QuestRoute.h"

using namespace Sapphire;

// In the Wake of Death
class JobWhm580 : public ScriptAPI::QuestRoute
{
public:
  JobWhm580() : QuestRoute( 67259 )
  {
    step( 0, Trigger::Talk, 1013623, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1013624, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 2005859, { dialogue( 5 ) } ).interact( 43 ).ambush( 1, { 5890201, 5890202, 5890203, 5890204 } ).guardedBy( 5890205 );
    step( 3, Trigger::Talk, 1013625, { dialogue( 13 ) } );
    step( 4, Trigger::Talk, 2005861, { dialogue( 17 ) } ).interact( 43 ).ambush( 1, { 5890216, 5890217, 5890218, 5890219 } ).guardedBy( 5890220 );
    step( SeqFinish, Trigger::Talk, 1013625, { rewards( 26 ) } );
  }
};

EXPOSE_SCRIPT( JobWhm580 );
