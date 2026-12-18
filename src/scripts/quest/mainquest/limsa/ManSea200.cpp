#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Lominsan Envoy
class ManSea200 : public ScriptAPI::QuestRoute
{
public:
  ManSea200() : QuestRoute( 66082 )
  {
    step( 0, Trigger::Talk, 1002694, { prompt( 0 ), dialogue( 1, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 )
      .travel( 129, 4169071 );
    step( 1, Trigger::Talk, 1000972, { dialogue( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 2, Trigger::Talk, 1002695, { prompt( 4 ) } )
      .travel( 128, 4103402 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 3, Trigger::Talk, 2001668, { prompt( 7 ), dialogue( 8, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } )
      .interact( 11 )
      .travel( 132, 4102803 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 3, Trigger::Talk, 1002695, { prompt( 9 ) } ).travel( 128, 4103402, true );
    step( 4, Trigger::Talk, 1002830, { dialogue( 11 ) } )
      .travel( 132, 4103382 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 5, Trigger::Talk, 1000460, { prompt( 16 ), dialogue( 17 ), dialogue( 18, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } )
      .give( Counter::BH, 1 );
    step( 6, Trigger::Talk, 1000106, { prompt( 24 ) } ).travel( 132, 4103392 ).give( Counter::BH, 1 );
    step( 7, Trigger::Talk, 2001671, { prompt( 29 ), dialogue( 30, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } )
      .interact( 11 )
      .travel( 130, 4102780 )
      .give( Counter::BH, 1 );
    step( 7, Trigger::Talk, 1000106, { prompt( 31 ) } ).travel( 132, 4103392, true );
    step( 8, Trigger::Talk, 1004336, { dialogue( 35 ) } ).travel( 130, 4103339 ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1001821, { prompt( 42 ), dialogue( 43 ), dialogue( 44, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ), rewards( 45 ) } );
  }
};

EXPOSE_SCRIPT( ManSea200 );
