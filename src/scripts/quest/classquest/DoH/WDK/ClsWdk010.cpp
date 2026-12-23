#include "quest/QuestRoute.h"

using namespace Sapphire;

// Saving Captain Gairhard
class ClsWdk010 : public ScriptAPI::QuestRoute
{
public:
  ClsWdk010() : QuestRoute( 66075 )
  {
    step( 0, Trigger::Talk, 1000153, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1000162, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1000153, { prompt( 3 ), dialogue( 4, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 5376, 1, true } } );
    step( 3, Trigger::Talk, 1003072, { prompt( 5 ), dialogue( 6, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 1942, 1, true, false, 5671 } } );
    step( SeqFinish, Trigger::Talk, 1000153, { rewards( 7 ) } );
  }
};

EXPOSE_SCRIPT( ClsWdk010 );
