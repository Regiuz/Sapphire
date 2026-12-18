#include "quest/QuestRoute.h"

using namespace Sapphire;

// Meeting the Neighbors
class HeaVna113 : public ScriptAPI::QuestRoute
{
public:
  HeaVna113() : QuestRoute( 67128 )
  {
    step( 0, Trigger::Talk, 1011952, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1012060, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 2005409 ).interact( 56 ).count( Counter::AL, 3, 1 ).ambush( 1, { 5857532, 5857533 } );
    step( 2, Trigger::Talk, 2005410 ).interact( 56 ).count( Counter::AL, 3, 2 ).ambush( 3, { 5857535, 5857536 } );
    step( 2, Trigger::Talk, 2005411 ).interact( 56 ).count( Counter::AL, 3, 3 );
    step( SeqFinish, Trigger::Talk, 1012060, { rewards( 19 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna113 );
