#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Rematch
class ClsGla300 : public ScriptAPI::QuestRoute
{
public:
  ClsGla300() : QuestRoute( 65801 )
  {
    step( 0, Trigger::Talk, 1001739, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1001285, { dialogue( 1 ) } );
    step( 2, Trigger::Talk, 2001435, { dialogue( 3 ) } )
      .interact( 1 )
      .count( Counter::AL, 1, 1 )
      .ambush( 1, { 3987754, 3987753, 3987755 } )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 2, Trigger::Talk, 2001455, { dialogue( 6 ) } )
      .interact( 1 )
      .count( Counter::BH, 1, 2 )
      .ambush( 4, { 3995641, 3995643, 3995644 } )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 3, Trigger::Talk, 1001739, { prompt( 8 ), dialogue( 9 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 4, Trigger::Talk, 1004142, { prompt( 10 ), prompt( 11 ) } ).challenge( 23 );
    step( SeqFinish, Trigger::Talk, 1001739, { rewards( 19 ) } );
  }
};

EXPOSE_SCRIPT( ClsGla300 );
