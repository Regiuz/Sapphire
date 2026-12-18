#include "quest/QuestRoute.h"

using namespace Sapphire;

// Bolt, Chain, and Island
class HeaVna506 : public ScriptAPI::QuestRoute
{
public:
  HeaVna506() : QuestRoute( 67183 )
  {
    step( 0, Trigger::Talk, 1014570, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1012064, { dialogue( 3 ) } );
    step( 2, Trigger::Talk, 1013386, { dialogue( 5 ) } );
    step( 3, Trigger::Talk, 1013387, { prompt( 11 ) } );
    awaitDuty( 4 );
    step( 5, Trigger::Territory, 401, { dialogue( 21, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( SeqFinish, Trigger::Talk, 1014575, { rewards( 27 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna506 );
