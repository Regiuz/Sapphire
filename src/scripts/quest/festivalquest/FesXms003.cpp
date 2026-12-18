#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Gift of Joy (The Goblet)
class FesXms003 : public ScriptAPI::QuestRoute
{
public:
  FesXms003() : QuestRoute( 65785 )
  {
    step( 0, Trigger::Talk, 1010746, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 131146, { dialogue( 3 ) } )
      .count( Counter::AL, 4, 1 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 1, Trigger::Talk, 131153, { dialogue( 6 ) } )
      .count( Counter::AL, 4, 2 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 1, Trigger::Talk, 131154, { dialogue( 9 ) } )
      .count( Counter::AL, 4, 3 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 1, Trigger::Talk, 2005005, { dialogue( 12 ) } )
      .interact( 53 )
      .count( Counter::AL, 4, 4 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 2, Trigger::Talk, 1010746, { dialogue( 14 ) } ).give( Counter::CH, 1 );
    step( 3, Trigger::Talk, 1010750, { prompt( 16 ), dialogue( 17 ) } ).count( Counter::AH, 3, 1 );
    step( 3, Trigger::Talk, 1010751, { prompt( 18 ), dialogue( 19 ) } ).count( Counter::AH, 3, 2 );
    step( 3, Trigger::Talk, 1010752, { prompt( 21 ), dialogue( 22 ) } ).count( Counter::AH, 3, 3 );
    step( SeqFinish, Trigger::Talk, 1010746, { prompt( 24 ), rewards( 29 ) } );
  }
};

EXPOSE_SCRIPT( FesXms003 );
