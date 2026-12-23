#include "quest/QuestRoute.h"

using namespace Sapphire;

// Death of a Mailman
class SubPst010 : public ScriptAPI::QuestRoute
{
public:
  SubPst010() : QuestRoute( 67106 )
  {
    step( 0, Trigger::Talk, 1009153, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1006751, { prompt( 2 ), dialogue( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1009153, { prompt( 5 ), dialogue( 6 ) } );
    step( 3, Trigger::Talk, 2004573, { dialogue( 9, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).interact( 12 );
    step( 4, Trigger::Range, 4951060, { dialogue( 12 ) } ).ambush( 1, { 4979162, 4979163, 4979164, 4979165, 4979166 } );
    step( SeqFinish, Trigger::Talk, 1009721, { rewards( 23, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).interact( 35 );
  }
};

EXPOSE_SCRIPT( SubPst010 );
