#include "quest/QuestRoute.h"

using namespace Sapphire;

// Leves of Aleport
class SubSea902 : public ScriptAPI::QuestRoute
{
public:
  SubSea902() : QuestRoute( 66230 )
  {
    step( 0, Trigger::Talk, 1001791, { prompt( 0 ), dialogue( 1 ), dialogue( 2 ) } );
    step( 1, Trigger::Talk, 1001791, { dialogue( 3 ) } ).waitForTrial();
    step( SeqFinish, Trigger::Talk, 1001791, { rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( SubSea902 );
