#include "quest/QuestRoute.h"

using namespace Sapphire;

// Power of Deduction
class GaiUsa904 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa904() : QuestRoute( 66335 )
  {
    step( 0, Trigger::Talk, 1006240, { prompt( 0 ), dialogue( 1, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 1, Trigger::Talk, 1007541, { dialogue( 4 ) } )
      .interact( 1 ).ambush( 1, { 4299601 } ).guardedBy( 4299594 ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1002780, { prompt( 7 ), rewards( 8, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa904 );
