#include "quest/QuestRoute.h"

using namespace Sapphire;

// Black Squawk Down
class JobBlm560 : public ScriptAPI::QuestRoute
{
public:
  JobBlm560() : QuestRoute( 67217 )
  {
    step( 0, Trigger::Talk, 1006752, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Range, 5854746 ).ambush( 1, { 5854741, 5854742, 5854743 } );
    step( 2, Trigger::Talk, 1013055, { dialogue( 14 ) } ).interact( 34 );
    step( SeqFinish, Trigger::Talk, 1006752, { rewards( 16 ) } );
  }
};

EXPOSE_SCRIPT( JobBlm560 );
