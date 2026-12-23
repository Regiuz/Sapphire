#include "quest/QuestRoute.h"

using namespace Sapphire;

// King of the Hull
class SubCts004 : public ScriptAPI::QuestRoute
{
public:
  SubCts004() : QuestRoute( 67062 )
  {
    step( 0, Trigger::Talk, 1006975, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1009231, { dialogue( 2, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 2, Trigger::Talk, 1009382, { dialogue( 3 ) } );
    awaitDuty( 3 );
    step( SeqFinish, Trigger::Talk, 1009231, { prompt( 10 ), rewards( 11, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( SubCts004 );
