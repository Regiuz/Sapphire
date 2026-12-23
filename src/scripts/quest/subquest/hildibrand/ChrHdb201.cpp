#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Science of Deduction
class ChrHdb201 : public ScriptAPI::QuestRoute
{
public:
  ChrHdb201() : QuestRoute( 66851 )
  {
    step( 0, Trigger::Talk, 1005884, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1003931, { dialogue( 2, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1008709, { prompt( 4 ), dialogue( 5, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 3, Trigger::Talk, 1008713, { dialogue( 7 ) } ).count( Counter::AL, 3, 1 );
    step( 3, Trigger::Talk, 1002022, { dialogue( 9 ) } ).count( Counter::AL, 3, 2 );
    step( 3, Trigger::Talk, 1008715, { dialogue( 11 ) } ).count( Counter::AL, 3, 3 );
    step( 4, Trigger::Talk, 2003654, { dialogue( 20, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).interact( 1 );
    step( 5, Trigger::Talk, 2003656 ).count( Counter::AL, 4, 1 ).interact( 7 ).collect( Counter::BH ).give( Counter::BH, 4 );
    step( 5, Trigger::Talk, 2003657 ).count( Counter::AL, 4, 2 ).interact( 7 ).collect( Counter::BH ).give( Counter::BH, 4 );
    step( 5, Trigger::Talk, 2003658 ).count( Counter::AL, 4, 3 ).interact( 7 ).collect( Counter::BH ).give( Counter::BH, 4 );
    step( 5, Trigger::Talk, 2003659 ).count( Counter::AL, 4, 4 ).interact( 7 ).collect( Counter::BH ).give( Counter::BH, 4 );
    step( SeqFinish, Trigger::Talk, 1008716, { prompt( 39 ), rewards( 40 ) } );
  }
};

EXPOSE_SCRIPT( ChrHdb201 );
