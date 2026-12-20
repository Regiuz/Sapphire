#include "quest/QuestRoute.h"

using namespace Sapphire;

// Believe in Your Sylph
class GaiUsa402 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa402() : QuestRoute( 66280 )
  {
    step( 0, Trigger::Talk, 1000580, { prompt( 0 ), dialogue( 1, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 1, Trigger::Talk, 2001957, { dialogue( 2 ) } ).withoutProgress();
    step( 1, Trigger::AreaEmote, 4323294, { dialogue( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } )
      .when( 22 ).give( Counter::BH, 1 );
    for( uint8_t i = 0; i < 3; ++i )
    {
      step( 1, Trigger::Talk, 1007651 + i, { dialogue( 4 + i ) } ).withoutProgress();
      step( SeqFinish, Trigger::Talk, 1007651 + i, { dialogue( 9 + i ) } ).withoutProgress();
    }
    step( SeqFinish, Trigger::Talk, 1000168, { prompt( 7 ), rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa402 );
