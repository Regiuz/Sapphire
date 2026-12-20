#include "quest/QuestRoute.h"

using namespace Sapphire;

// Stray into the Shadows
class ClsRog101 : public ScriptAPI::QuestRoute
{
public:
  ClsRog101() : QuestRoute( 65662 )
  {
    step( 0, Trigger::Talk, 1009943, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1010198, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1010212, { dialogue( 3 ) } );
    step( 3, Trigger::Talk, 1010211, { dialogue( 5 ) } );
    step( 4, Trigger::Range, 5102250, { dialogue( 6 ) } ).count( Counter::BL, 1, 1 ).hidden( 9 );
    step( 4, Trigger::Range, 5098053, { dialogue( 7 ) } ).count( Counter::AL, 1, 2 ).hidden( 10 );
    step( 4, Trigger::Range, 5098095, { dialogue( 8 ) } ).count( Counter::BH, 1, 3 ).hidden( 11 );
    step( 5, Trigger::Talk, 1010213, { dialogue( 12 ) } );
    step( 6, Trigger::Talk, 1010213, { prompt( 13 ) } ).challenge( 90 );
    step( 7, Trigger::Talk, 1010213, { dialogue( 16 ) } );
    step( SeqFinish, Trigger::Talk, 1009943, { dialogue( 17 ), rewards( 18 ) } );
  }
};

EXPOSE_SCRIPT( ClsRog101 );
