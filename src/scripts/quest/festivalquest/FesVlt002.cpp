#include "quest/QuestRoute.h"

using namespace Sapphire;

// Sweet, Sweet Love
class FesVlt002 : public ScriptAPI::QuestRoute
{
public:
  FesVlt002() : QuestRoute( 66834 )
  {
    step( 0, Trigger::Talk, 1005591, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1001691, { dialogue( 2 ) } ).give( Counter::BL, 1 ).give( Counter::CH, 1 );
    step( 2, Trigger::Talk, 1005593, { dialogue( 3 ) } )
      .count( Counter::AH, 2, 1 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 2, Trigger::Talk, 1005594, { dialogue( 5 ) } )
      .count( Counter::AH, 2, 2 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 3, Trigger::Talk, 1001691, { prompt( 7 ), dialogue( 8 ) } ).give( Counter::BL, 1 ).give( Counter::CH, 1 );
    step( 4, Trigger::Talk, 1005595, { dialogue( 10 ) } )
      .count( Counter::AH, 2, 1 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 4, Trigger::Talk, 1005596, { dialogue( 13 ) } )
      .count( Counter::AH, 2, 2 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 5, Trigger::Talk, 1001691, { prompt( 17 ), dialogue( 18 ) } ).give( Counter::BL, 1 ).give( Counter::CH, 1 );
    step( 6, Trigger::Talk, 1005597, { dialogue( 22 ) } )
      .count( Counter::AH, 2, 1 )
      .give( Counter::BH, 2 )
      .give( Counter::BL, 2 );
    step( 6, Trigger::Talk, 1005598, { dialogue( 25 ) } )
      .count( Counter::AH, 2, 2 )
      .give( Counter::BH, 2 )
      .give( Counter::BL, 2 );
    step( SeqFinish, Trigger::Talk, 1001691, { prompt( 31 ), rewards( 32 ) } );
  }
};

EXPOSE_SCRIPT( FesVlt002 );
