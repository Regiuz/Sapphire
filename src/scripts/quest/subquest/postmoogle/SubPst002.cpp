#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Debt Unpaid
class SubPst002 : public ScriptAPI::QuestRoute
{
public:
  SubPst002() : QuestRoute( 67019 )
  {
    step( 0, Trigger::Talk, 1009153, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1000972, { prompt( 2 ), dialogue( 3 ) } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1003601, { dialogue( 5 ) } ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1009183, { dialogue( 8 ) } ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 1009183, { dialogue( 14, NONE ) } ).withoutProgress();
    step( 4, Trigger::UseItem, 1009183, { dialogue( 15, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).interact( 1 );
    step( 5, Trigger::Talk, 1009666, { dialogue( 23, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 6, Trigger::Talk, 1002626, { dialogue( 29 ) } );
    step( 7, Trigger::Talk, 2004272 ).interact( 6 ).give( Counter::BH, 1 );
    step( 8, Trigger::Talk, 1009184, { prompt( 45 ), dialogue( 46 ) } );
    step( 9, Trigger::Talk, 1000972, { dialogue( 53, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( SeqFinish, Trigger::Talk, 1009153, { rewards( 57 ) } );
  }
};

EXPOSE_SCRIPT( SubPst002 );
