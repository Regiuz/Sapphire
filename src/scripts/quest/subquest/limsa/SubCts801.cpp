#include "quest/QuestRoute.h"

using namespace Sapphire;

// Beauty Is Only Scalp Deep
class SubCts801 : public ScriptAPI::QuestRoute
{
public:
  SubCts801() : QuestRoute( 66746 )
  {
    step( 0, Trigger::Talk, 1003601, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1005516, { dialogue( 2 ) } );
    step( 2, Trigger::Emote, 1005515, { dialogue( 3 ) } )
      .when( 12 )
      .give( Counter::CH, 1 )
      .give( Counter::CL, 1 )
      .give( Counter::DH, 1 );
    step( 3, Trigger::Talk, 1001000, { dialogue( 8 ) } )
      .count( Counter::BL, 1, 1 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 )
      .give( Counter::CH, 1 );
    step( 3, Trigger::Talk, 1000153, { dialogue( 9 ) } )
      .count( Counter::AL, 1, 2 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 )
      .give( Counter::CH, 1 );
    step( 3, Trigger::Talk, 1002299, { dialogue( 10 ) } )
      .count( Counter::BH, 1, 3 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 )
      .give( Counter::CH, 1 );
    step( SeqFinish, Trigger::Talk, 1005515, { prompt( 13 ), rewards( 14, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( SubCts801 );
