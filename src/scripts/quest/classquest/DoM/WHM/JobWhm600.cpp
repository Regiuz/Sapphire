#include "quest/QuestRoute.h"

using namespace Sapphire;

// Hands of Healing
class JobWhm600 : public ScriptAPI::QuestRoute
{
public:
  JobWhm600() : QuestRoute( 67261 )
  {
    step( 0, Trigger::Talk, 1006751, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1013609, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1006751, { dialogue( 4 ) } );
    step( 3, Trigger::Talk, 1013632, { dialogue( 7 ) } );
    step( 4, Trigger::Talk, 1013635, { prompt( 13 ) } ).challenge( 134 );
    step( 5, Trigger::Talk, 1013639, { dialogue( 21, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( 6, Trigger::Talk, 1013639, { dialogue( 24 ) } );
    step( SeqFinish, Trigger::Talk, 1006751, { rewards( 31 ) } );
  }
};

EXPOSE_SCRIPT( JobWhm600 );
