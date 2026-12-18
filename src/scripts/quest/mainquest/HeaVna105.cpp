#include "quest/QuestRoute.h"

using namespace Sapphire;

// Work in Progress
class HeaVna105 : public ScriptAPI::QuestRoute
{
public:
  HeaVna105() : QuestRoute( 67120 )
  {
    step( 0, Trigger::Talk, 1011231, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1011236, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 2005403 ).interact( 50 ).count( Counter::AL, 3, 1 ).ambush( 1, { 5856610, 5856611 } );
    step( 2, Trigger::Talk, 2005404 ).interact( 50 ).count( Counter::AL, 3, 2 ).ambush( 3, { 5856612, 5856613, 5856614 } );
    step( 2, Trigger::Talk, 2005405 ).interact( 50 ).count( Counter::AL, 3, 3 ).ambush( 6, { 5856615, 5856616 } );
    step( SeqFinish, Trigger::Talk, 1011236, { rewards( 25 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna105 );
