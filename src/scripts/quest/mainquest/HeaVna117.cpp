#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Reward Long in Coming
class HeaVna117 : public ScriptAPI::QuestRoute
{
public:
  HeaVna117() : QuestRoute( 67132 )
  {
    step( 0, Trigger::Talk, 1012368, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1011952, { dialogue( 7 ) } );
    step( 2, Trigger::Talk, 1012375, { dialogue( 10 ) } );
    step( SeqFinish, Trigger::Talk, 1012329, { rewards( 16 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna117 );
