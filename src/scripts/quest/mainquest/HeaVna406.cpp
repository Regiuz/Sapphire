#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Spice of Life
class HeaVna406 : public ScriptAPI::QuestRoute
{
public:
  HeaVna406() : QuestRoute( 67529 )
  {
    step( 0, Trigger::Talk, 1013332, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1011192, { dialogue( 3 ) } );
    step( 2, Trigger::Talk, 1013196, { dialogue( 4 ) } );
    step( SeqFinish, Trigger::Talk, 1011192, { prompt( 6 ), rewards( 7 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna406 );
