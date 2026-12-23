#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Wrath of Qarn
class SubCts108 : public ScriptAPI::QuestRoute
{
public:
  SubCts108() : QuestRoute( 65632 )
  {
    step( 0, Trigger::Talk, 1005524, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1010365, { dialogue( 2, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 2, Trigger::Talk, 1006220, { dialogue( 5 ) } );
    awaitDuty( 3 );
    step( 4, Trigger::Territory, 146, { dialogue( 13, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( SeqFinish, Trigger::Talk, 1010365, { rewards( 18, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( SubCts108 );
