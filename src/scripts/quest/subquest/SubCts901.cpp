#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Ultimate Ballad
class SubCts901 : public ScriptAPI::QuestRoute
{
public:
  SubCts901() : QuestRoute( 66844 )
  {
    step( 0, Trigger::Talk, 1006950, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1008278, { dialogue( 2, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    awaitDuty( 2 );
    step( SeqFinish, Trigger::Talk, 1008278, { rewards( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( SubCts901 );
