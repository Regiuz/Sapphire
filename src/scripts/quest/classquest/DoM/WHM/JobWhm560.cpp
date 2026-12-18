#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Dark Blight Writhes
class JobWhm560 : public ScriptAPI::QuestRoute
{
public:
  JobWhm560() : QuestRoute( 67258 )
  {
    step( 0, Trigger::Talk, 1013614, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1013619, { dialogue( 2 ) } );
    step( 2, Trigger::Hit, 1013620, { dialogue( 7 ) } ).when( 135 );
    step( 3, Trigger::Talk, 2005857 ).interact( 43 ).ambush( 1, { 5890173, 5890176, 5890177, 5890178 } ).guardedBy( 5890181 );
    step( SeqFinish, Trigger::Talk, 1013623, { rewards( 25 ) } );
  }
};

EXPOSE_SCRIPT( JobWhm560 );
