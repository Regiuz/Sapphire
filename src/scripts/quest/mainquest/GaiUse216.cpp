#include "quest/QuestRoute.h"

using namespace Sapphire;

// Into the Heart of the Whorl
class GaiUse216 : public ScriptAPI::QuestRoute
{
public:
  GaiUse216() : QuestRoute( 66896 )
  {
    step( 0, Trigger::Talk, 1008803, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1001029, { prompt( 3 ) } ).travel( 198, 4628787, true );
    step( 1, Trigger::Talk, 1002694, { dialogue( 2, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( 2, Trigger::Talk, 1001029, { prompt( 14 ) } ).travel( 198, 4628787, true );
    step( 2, Trigger::Talk, 1008679, { dialogue( 9 ) } );
    step( 3, Trigger::Talk, 1008692, { dialogue( 15 ) } );
    step( SeqFinish, Trigger::Talk, 1008693, { rewards( 21 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse216 );
