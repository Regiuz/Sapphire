#include "quest/QuestRoute.h"

using namespace Sapphire;

// Back from the Wood
class GaiUsa404 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa404() : QuestRoute( 66282 )
  {
    step( 0, Trigger::Talk, 1000168, { prompt( 0 ), dialogue( 1, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 1, Trigger::Talk, 1003785, { dialogue( 2 ) } );
    step( 2, Trigger::Territory, 212, { dialogue( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( SeqFinish, Trigger::Talk, 1006688, { rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa404 );
