#include "quest/QuestRoute.h"

using namespace Sapphire;

// Hostages to Fortune
class SubPst015 : public ScriptAPI::QuestRoute
{
public:
  SubPst015() : QuestRoute( 67111 )
  {
    step( 0, Trigger::Talk, 1009153, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1006406, { prompt( 2 ), dialogue( 3 ) } );
    step( 2, Trigger::Range, 5097919 ).ambush( 1, { 5097997, 5097998 } ).countDefeats( Counter::AL, 1 );
    step( 3, Trigger::Talk, 1010405, { dialogue( 11 ) } );
    step( 4, Trigger::Talk, 1010407, { dialogue( 16 ) } );
    step( 5, Trigger::Talk, 1010408, { dialogue( 18 ) } );
    step( 6, Trigger::Talk, 1006406, { dialogue( 20 ) } );
    step( 7, Trigger::Talk, 1010409, { dialogue( 21 ) } );
    step( 8, Trigger::Talk, 1006406, { dialogue( 23 ) } );
    step( 9, Trigger::Talk, 1010410, { dialogue( 25, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 10, Trigger::Talk, 1010509, { dialogue( 29 ) } );
    step( 11, Trigger::Talk, 1010409, { dialogue( 32 ) } );
    step( SeqFinish, Trigger::Talk, 1006406, { rewards( 37, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( SubPst015 );
