#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Steps of Faith
class GaiUse607 : public ScriptAPI::QuestRoute
{
public:
  GaiUse607() : QuestRoute( 65955 )
  {
    step( 0, Trigger::Talk, 1006454, { prompt( 0 ), dialogue( 1 ) } );
    awaitDuty( 1 );
    step( 2, Trigger::Territory, 155, { dialogue( 3, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( 3, Trigger::Talk, 1010978, { dialogue( 4 ) } );
    step( SeqFinish, Trigger::Talk, 1010897, { rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse607 );
