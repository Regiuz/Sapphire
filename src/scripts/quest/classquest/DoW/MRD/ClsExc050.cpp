#include "quest/QuestRoute.h"

using namespace Sapphire;

// Axe in the Stone
class ClsExc050 : public ScriptAPI::QuestRoute
{
public:
  ClsExc050() : QuestRoute( 65849 )
  {
    step( 0, Trigger::Talk, 1000927, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1002680, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1002108, { dialogue( 3 ) } );
    step( 3, Trigger::Hit, 2001480, { dialogue( 5 ) } ).when( 31 ).count( Counter::AL, 3, 1 );
    step( 3, Trigger::Hit, 2001481, { dialogue( 7 ) } ).when( 31 ).count( Counter::AL, 3, 2 );
    step( 3, Trigger::Hit, 2001482, { dialogue( 9 ) } ).when( 31 ).count( Counter::AL, 3, 3 );
    step( 4, Trigger::Talk, 1002108, { dialogue( 11 ) } );
    step( 5, Trigger::Hit, 2001483, { dialogue( 13 ) } ).when( 35 ).count( Counter::AL, 3, 1 );
    step( 5, Trigger::Hit, 2001484, { dialogue( 15 ) } ).when( 35 ).count( Counter::AL, 3, 2 );
    step( 5, Trigger::Hit, 2001485, { dialogue( 17 ) } ).when( 35 ).count( Counter::AL, 3, 3 );
    step( 6, Trigger::Talk, 1002108, { dialogue( 19 ) } );
    step( 7, Trigger::Talk, 1000927, { dialogue( 21 ) } );
    step( 8, Trigger::Talk, 1002679, { dialogue( 24 ) } );
    step( 9, Trigger::Talk, 2000284, { dialogue( 27 ) } ).interact( 1 );
    step( 10, Trigger::Range, 4021195, { prompt( 33 ) } ).challenge( 25 );
    step( SeqFinish, Trigger::Talk, 1000927, { rewards( 42 ) } );
  }
};

EXPOSE_SCRIPT( ClsExc050 );
