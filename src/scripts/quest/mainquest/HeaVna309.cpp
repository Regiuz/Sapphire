#include "quest/QuestRoute.h"

using namespace Sapphire;

// Worse than Dragons
class HeaVna309 : public ScriptAPI::QuestRoute
{
public:
  HeaVna309() : QuestRoute( 67146 )
  {
    step( 0, Trigger::Talk, 1011916, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1012615, { dialogue( 5 ) } );
    step( 2, Trigger::Range, 5864375 ).ambush( 1, { 5864380, 5864381, 5864382 } );
    step( 3, Trigger::Range, 5864376 ).ambush( 1, { 5864383, 5864384 } );
    step( SeqFinish, Trigger::Talk, 2005489, { rewards( 19 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna309 );
