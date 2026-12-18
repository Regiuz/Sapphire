#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Face of Thal
class ClsGla200 : public ScriptAPI::QuestRoute
{
public:
  ClsGla200() : QuestRoute( 65799 )
  {
    step( 0, Trigger::Talk, 1001739, { prompt( 0 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1004140, { prompt( 1 ), dialogue( 2 ) } ).give( Counter::BL, 1 ).give( Counter::CH, 1 );
    step( 2, Trigger::Talk, 1001438, { dialogue( 3 ) } )
      .count( Counter::AL, 2, 1 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 2, Trigger::Talk, 1001462, { dialogue( 5 ) } )
      .count( Counter::AL, 2, 2 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 2, Trigger::Talk, 2001434, { dialogue( 7 ) } )
      .interact( 2 )
      .count( Counter::BH, 1, 3 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 3, Trigger::Talk, 1004140, { prompt( 10 ), dialogue( 11 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 4, Trigger::Talk, 1001285, { prompt( 13 ), dialogue( 14 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 5, Trigger::Talk, 1001739, { dialogue( 15 ) } ).give( Counter::BL, 1 ).give( Counter::CH, 1 );
    step( 6, Trigger::Talk, 1004092, { prompt( 18 ) } ).challenge( 21 );
    step( SeqFinish, Trigger::Talk, 1001739, { rewards( 22 ) } );
  }
};

EXPOSE_SCRIPT( ClsGla200 );
