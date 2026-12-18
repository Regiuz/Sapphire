#include "quest/QuestRoute.h"

using namespace Sapphire;

// Pincer Maneuver
class ClsAcn200 : public ScriptAPI::QuestRoute
{
public:
  ClsAcn200() : QuestRoute( 65995 )
  {
    step( 0, Trigger::Talk, 1000909, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1003505, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1000938, { dialogue( 3 ) } );
    step( 3, Trigger::Talk, 1000909, { dialogue( 4 ) } );
    step( 4, Trigger::Talk, 1005215, { dialogue( 5 ) } );
    step( 5, Trigger::Talk, 1005217, { dialogue( 7 ) } );
    step( 6, Trigger::Talk, 2002010, { prompt( 11 ) } ).interact( 12 ).challenge( 52 );
    step( SeqFinish, Trigger::Talk, 1000909, { rewards( 13 ) } );
  }
};

EXPOSE_SCRIPT( ClsAcn200 );
