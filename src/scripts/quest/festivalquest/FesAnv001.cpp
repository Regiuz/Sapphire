#include "quest/QuestRoute.h"

using namespace Sapphire;

// What Blooms in the Night
class FesAnv001 : public ScriptAPI::QuestRoute
{
public:
  FesAnv001() : QuestRoute( 67082 )
  {
    step( 0, Trigger::Talk, 1009489, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1000980, { dialogue( 2 ) } ).count( Counter::AL, 3, 1 );
    step( 1, Trigger::Talk, 1002079, { dialogue( 4 ) } ).count( Counter::AL, 3, 2 );
    step( 1, Trigger::Talk, 1000938, { dialogue( 6 ) } ).count( Counter::AL, 3, 3 );
    step( 2, Trigger::Talk, 1009489, { dialogue( 8 ), dialogue( 11, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( SeqFinish, Trigger::Talk, 1009490, { rewards( 12 ) } );
  }
};

EXPOSE_SCRIPT( FesAnv001 );
