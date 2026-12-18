#include "quest/QuestRoute.h"

using namespace Sapphire;

// Heavenly Power
class FesNyr004 : public ScriptAPI::QuestRoute
{
public:
  FesNyr004() : QuestRoute( 66831 )
  {
    step( 0, Trigger::Talk, 1005662, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1005663, { dialogue( 3 ) } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 2002962, { dialogue( 4 ) } )
      .interact( 15 )
      .count( Counter::AL, 5, 1 )
      .give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 2002963, { dialogue( 7 ) } )
      .interact( 15 )
      .count( Counter::AL, 5, 2 )
      .give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 2002964, { dialogue( 10 ) } )
      .interact( 15 )
      .count( Counter::AL, 5, 3 )
      .give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 2002965, { dialogue( 13 ) } )
      .interact( 15 )
      .count( Counter::AL, 5, 4 )
      .give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 2002966, { dialogue( 16 ) } )
      .interact( 15 )
      .count( Counter::AL, 5, 5 )
      .give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1005669, { prompt( 20 ), dialogue( 21 ) } ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 2002967, { dialogue( 22 ) } ).interact( 15 ).give( Counter::BH, 1 );
    step( 5, Trigger::Talk, 1005669, { prompt( 26 ), dialogue( 27 ) } ).give( Counter::BH, 1 );
    step( 6, Trigger::Talk, 1005663, { dialogue( 28 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1005662, { prompt( 32 ), rewards( 33 ) } );
  }
};

EXPOSE_SCRIPT( FesNyr004 );
