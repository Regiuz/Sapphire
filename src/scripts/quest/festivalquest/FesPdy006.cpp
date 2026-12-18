#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Real Peach
class FesPdy006 : public ScriptAPI::QuestRoute
{
public:
  FesPdy006() : QuestRoute( 66843 )
  {
    step( 0, Trigger::Talk, 1004093, { prompt( 0 ), dialogue( 1 ), dialogue( 2 ) } );
    step( 1, Trigger::Emote, 2003536, { dialogue( 3 ) } ).when( 11 ).count( Counter::BL, 1, 1 );
    step( 1, Trigger::Emote, 2003534, { dialogue( 4 ) } ).when( 11 ).count( Counter::AL, 1, 2 );
    step( 1, Trigger::Emote, 2003535, { dialogue( 5 ) } ).when( 11 ).count( Counter::BH, 1, 3 );
    step( 2, Trigger::Talk, 1004093, { prompt( 9 ), dialogue( 10 ) } ).give( Counter::CH, 1 );
    step( 3, Trigger::Talk, 2003539, { dialogue( 26 ) } )
      .interact( 32 )
      .count( Counter::BL, 1, 1 )
      .give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 2003537, { dialogue( 27 ) } )
      .interact( 32 )
      .count( Counter::AL, 1, 2 )
      .give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 2003538, { dialogue( 28 ) } )
      .interact( 32 )
      .count( Counter::BH, 1, 3 )
      .give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1004093, { prompt( 52 ), rewards( 54 ) } );
  }
};

EXPOSE_SCRIPT( FesPdy006 );
