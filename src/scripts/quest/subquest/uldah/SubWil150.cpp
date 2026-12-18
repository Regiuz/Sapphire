#include "quest/QuestRoute.h"

using namespace Sapphire;

// Leves of Horizon
class SubWil150 : public ScriptAPI::QuestRoute
{
public:
  SubWil150() : QuestRoute( 66223 )
  {
    step( 0, Trigger::Talk, 1001794, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1001796, { dialogue( 1 ), dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1001796, { dialogue( 3 ) } ).waitForTrial();
    step( SeqFinish, Trigger::Talk, 1001796, { rewards( 7 ) } );
  }
};

EXPOSE_SCRIPT( SubWil150 );
