#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Road Less Traveled
class GaiUse416 : public ScriptAPI::QuestRoute
{
public:
  GaiUse416() : QuestRoute( 65622 )
  {
    step( 0, Trigger::Talk, 1010042, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1009984, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1006384, { dialogue( 6 ) } );
    step( SeqFinish, Trigger::Talk, 1007603, { rewards( 9, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
  }
};

EXPOSE_SCRIPT( GaiUse416 );
