#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Ul'dahn Envoy
class ManWil200 : public ScriptAPI::QuestRoute
{
public:
  ManWil200() : QuestRoute( 66064 )
  {
    step( 0, Trigger::Talk, 1004004, { prompt( 0 ), dialogue( 1, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 1, Trigger::Talk, 1001353, { dialogue( 2, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    // Both initial ticket and boarding prompts cancel on No and return no values on Yes.
    // The re-entry prompts (9 and 31) return the choice explicitly.
    step( 2, Trigger::Talk, 1004433, { promptWithEmptySuccess( 4 ) } )
      .travel( 130, 4103351 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 3, Trigger::Talk, 2001667, { promptWithEmptySuccess( 7 ), dialogue( 8, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } )
      .interact( 11 )
      .travel( 128, 4102790 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 3, Trigger::Talk, 1004433, { prompt( 9 ) } ).travel( 130, 4103351, true );
    // The attendant opens the gate. Only the officer beyond it advances the quest.
    step( 4, Trigger::Talk, 1002703, { promptWithEmptySuccess( 12 ) } ).travel( 128, 4103399, true );
    step( 4, Trigger::Talk, 1002693, { dialogue( 11 ) } )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 5, Trigger::Talk, 1001029, { prompt( 16 ), dialogue( 17 ), dialogue( 18, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 6, Trigger::Talk, 1002695, { promptWithEmptySuccess( 24 ) } )
      .travel( 128, 4103402 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 7, Trigger::Talk, 2001670, { promptWithEmptySuccess( 29 ), dialogue( 30, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } )
      .interact( 11 )
      .travel( 132, 4102803 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 7, Trigger::Talk, 1002695, { prompt( 31 ) } ).travel( 128, 4103402, true );
    step( 8, Trigger::Talk, 1000109, { promptWithEmptySuccess( 37 ) } ).travel( 132, 4103382, true );
    step( 8, Trigger::Talk, 1002830, { dialogue( 35 ) } )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( SeqFinish, Trigger::Talk, 1000460, { prompt( 42 ), dialogue( 43 ), dialogue( 44, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ), rewards( 45 ) } );
  }
};

EXPOSE_SCRIPT( ManWil200 );
