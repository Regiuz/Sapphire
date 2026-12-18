#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Mountain That Strides
class ClsExc200 : public ScriptAPI::QuestRoute
{
public:
  ClsExc200() : QuestRoute( 65853 )
  {
    step( 0, Trigger::Talk, 1000927, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1002682, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1002112, { dialogue( 3 ) } );
    step( 3, Trigger::Talk, 1002683, { dialogue( 4 ) } );
    step( 4, Trigger::Talk, 1002113, { dialogue( 5 ) } );
    step( 5, Trigger::Talk, 2000289, { dialogue( 6 ) } )
      .interact( 16 )
      .count( Counter::AH, 2, 1 )
      .ambush( 1, { 3633780, 3633781 } )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 5, Trigger::Talk, 2000290, { dialogue( 8 ) } )
      .interact( 16 )
      .count( Counter::AH, 2, 2 )
      .ambush( 3, { 3633884, 3633885 } )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 6, Trigger::Talk, 1002684, { prompt( 11 ), prompt( 12 ) } ).challenge( 26 );
    step( 7, Trigger::Talk, 1002112, { dialogue( 17 ) } ).give( Counter::BL, 1 ).give( Counter::CH, 1 );
    step( SeqFinish, Trigger::Talk, 1000927, { rewards( 21 ) } );
  }
};

EXPOSE_SCRIPT( ClsExc200 );
