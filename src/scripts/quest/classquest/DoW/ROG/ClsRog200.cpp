#include "quest/QuestRoute.h"

using namespace Sapphire;

// Grinners in the Mist
class ClsRog200 : public ScriptAPI::QuestRoute
{
public:
  ClsRog200() : QuestRoute( 65682 )
  {
    step( 0, Trigger::Talk, 1009943, { prompt( 0 ), dialogue( 1 ), dialogue( 2 ) } );
    step( 1, Trigger::Talk, 1010238, { dialogue( 3 ) } );
    step( 2, Trigger::Range, 5107907, { dialogue( 9 ) } ).hidden( 16 );
    step( 3, Trigger::Talk, 1010238, { dialogue( 17 ) } );
    step( 4, Trigger::Talk, 1010242, { dialogue( 23 ) } ).ambush( 1, { 5110355, 5110356 } );
    step( 5, Trigger::Talk, 1010242, { dialogue( 35 ) } );
    step( 6, Trigger::Talk, 1009943, { dialogue( 41 ) } );
    step( 7, Trigger::Talk, 1010237, { prompt( 48 ) } ).challenge( 93 );
    step( 8, Trigger::Talk, 1010237, { dialogue( 55 ) } );
    step( SeqFinish, Trigger::Talk, 1009943, { rewards( 61 ) } );
  }
};

EXPOSE_SCRIPT( ClsRog200 );
