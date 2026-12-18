#include "quest/QuestRoute.h"

using namespace Sapphire;

// Noble Indiscretions
class HeaVna407 : public ScriptAPI::QuestRoute
{
public:
  HeaVna407() : QuestRoute( 67530 )
  {
    step( 0, Trigger::Talk, 1011192, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1011222, { prompt( 2 ), dialogue( 3 ) } );
    step( SeqFinish, Trigger::Talk, 1011192, { rewards( 5 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna407 );
