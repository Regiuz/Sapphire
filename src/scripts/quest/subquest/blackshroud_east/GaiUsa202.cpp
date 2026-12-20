#include "quest/QuestRoute.h"

using namespace Sapphire;

// Spirited Away
class GaiUsa202 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa202() : QuestRoute( 66261 )
  {
    step( 0, Trigger::Talk, 1000580, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1000168, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1000734, { dialogue( 3 ) } );
    step( SeqFinish, Trigger::Talk, 1000590, { rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa202 );
