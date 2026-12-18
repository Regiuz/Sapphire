#include "quest/QuestRoute.h"

using namespace Sapphire;

// On Holy Ground
class ClsGla250 : public ScriptAPI::QuestRoute
{
public:
  ClsGla250() : QuestRoute( 65800 )
  {
    step( 0, Trigger::Talk, 1001739, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1004225, { dialogue( 1 ) } ).ambush( 1, { 3986472, 3995627, 3995631 } );
    step( 2, Trigger::Talk, 1004225, { dialogue( 2 ) } );
    step( 3, Trigger::Talk, 1001739, { dialogue( 3 ) } );
    step( 4, Trigger::Talk, 1002277, { dialogue( 4 ) } );
    step( 5, Trigger::Talk, 1004141, { prompt( 6 ) } ).challenge( 22 );
    step( SeqFinish, Trigger::Talk, 1001739, { rewards( 9 ) } );
  }
};

EXPOSE_SCRIPT( ClsGla250 );
