#include "quest/QuestRoute.h"

using namespace Sapphire;

// Spirits Most Foul
class SubPst005 : public ScriptAPI::QuestRoute
{
public:
  SubPst005() : QuestRoute( 67067 )
  {
    step( 0, Trigger::Talk, 1009153, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1000705, { prompt( 2 ), dialogue( 3 ) } );
    step( 2, Trigger::Talk, 1006238, { dialogue( 5 ) } );
    step( 3, Trigger::Talk, 1000338, { dialogue( 7 ) } ).count( Counter::AL, 3, 1 );
    step( 3, Trigger::Talk, 1000340, { dialogue( 8 ) } ).count( Counter::AL, 3, 2 );
    step( 3, Trigger::Talk, 1000312, { dialogue( 9 ) } ).count( Counter::AL, 3, 3 );
    step( 4, Trigger::Talk, 2004282, { dialogue( 13, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).interact( 1 );
    step( SeqFinish, Trigger::Talk, 1000705, { rewards( 17 ) } );
  }
};

EXPOSE_SCRIPT( SubPst005 );
