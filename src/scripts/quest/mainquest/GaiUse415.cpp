#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Instruments of Our Deliverance
class GaiUse415 : public ScriptAPI::QuestRoute
{
public:
  GaiUse415() : QuestRoute( 65620 )
  {
    step( 0, Trigger::Talk, 1008969, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1009996, { dialogue( 3, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( 2, Trigger::Talk, 1009996, { dialogue( 5 ) } );
    step( 3, Trigger::Talk, 1010054, { dialogue( 7 ) } );
    awaitDuty( 4 );
    step( 5, Trigger::Territory, 155, { dialogue( 12, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( SeqFinish, Trigger::Talk, 1010042, { rewards( 13 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse415 );
