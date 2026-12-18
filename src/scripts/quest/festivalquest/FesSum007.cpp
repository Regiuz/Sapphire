#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Rousing Douse
class FesSum007 : public ScriptAPI::QuestRoute
{
public:
  FesSum007() : QuestRoute( 67076 )
  {
    step( 0, Trigger::Talk, 1009248, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1009590, { dialogue( 2 ) } );
    step( 2, Trigger::Hit, 2004307, { dialogue( 3 ) } ).when( 2620 ).count( Counter::AH, 3, 1 );
    step( 2, Trigger::Hit, 2004308, { dialogue( 5 ) } ).when( 2620 ).count( Counter::AH, 3, 2 );
    step( 2, Trigger::Hit, 2004309, { dialogue( 7 ) } ).when( 2620 ).count( Counter::AH, 3, 3 );
    step( 2, Trigger::Hit, 2004310, { dialogue( 9 ) } ).when( 2620 ).count( Counter::AH, 3, 4 );
    step( 2, Trigger::Hit, 2004311, { dialogue( 11 ) } ).when( 2620 ).count( Counter::AH, 3, 5 );
    step( 2, Trigger::Hit, 2004312, { dialogue( 13 ) } ).when( 2620 ).count( Counter::AH, 3, 6 );
    step( SeqFinish, Trigger::Talk, 1009248, { rewards( 34 ) } );
  }
};

EXPOSE_SCRIPT( FesSum007 );
