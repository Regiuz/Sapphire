#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Fault in Our Cards
class FesVlt202 : public ScriptAPI::QuestRoute
{
public:
  FesVlt202() : QuestRoute( 67755 )
  {
    step( 0, Trigger::Talk, 1016436, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::CH, 1 );
    step( 1, Trigger::Talk, 1016438, { prompt( 2 ), dialogue( 3 ), dialogue( 4, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } )
      .count( Counter::AH, 3, 1 );
    step( 1, Trigger::Talk, 1016439, { prompt( 7 ), dialogue( 8 ), dialogue( 9, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } )
      .count( Counter::AH, 3, 2 );
    step( 1, Trigger::Talk, 1016437, { prompt( 12 ), dialogue( 13 ), dialogue( 14, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } )
      .count( Counter::AH, 3, 3 );
    step( SeqFinish, Trigger::Talk, 1016436, { rewards( 18 ) } );
  }
};

EXPOSE_SCRIPT( FesVlt202 );
