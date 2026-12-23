#include "quest/QuestRoute.h"

using namespace Sapphire;

// All in the Family
class SubPst016 : public ScriptAPI::QuestRoute
{
public:
  SubPst016() : QuestRoute( 67112 )
  {
    step( 0, Trigger::Talk, 1009153, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1006211, { prompt( 2 ), dialogue( 3 ) } );
    step( 2, Trigger::Talk, 2004879 ).interact( 2 ).count( Counter::AL, 3, 1 ).collect( Counter::BH ).give( Counter::BH, 3 );
    step( 2, Trigger::Talk, 2004880 ).interact( 2 ).count( Counter::AL, 3, 2 ).collect( Counter::BH ).give( Counter::BH, 3 );
    step( 2, Trigger::Talk, 2004881 ).interact( 2 ).count( Counter::AL, 3, 3 ).collect( Counter::BH ).give( Counter::BH, 3 );
    step( 2, Trigger::Talk, 2004882 ).interact( 2 ).count( Counter::AL, 3, 4 ).collect( Counter::BH ).give( Counter::BH, 3 );
    step( 2, Trigger::Talk, 2004883 ).interact( 2 ).count( Counter::AL, 3, 5 ).collect( Counter::BH ).give( Counter::BH, 3 );
    step( 2, Trigger::Talk, 2004884 ).interact( 2 ).count( Counter::AL, 3, 6 ).collect( Counter::BH ).give( Counter::BH, 3 );
    step( 3, Trigger::Talk, 1006211, { prompt( 18 ), dialogue( 19 ) } );
    step( 4, Trigger::Talk, 1006196, { dialogue( 21 ) } );
    step( 5, Trigger::Range, 5102097 ).ambush( 1, { 5102094, 5102095 } );
    step( 6, Trigger::Talk, 1010417, { dialogue( 33 ) } ).interact( 35 );
    step( 7, Trigger::Talk, 1006196, { dialogue( 36 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006211, { prompt( 38 ), rewards( 39, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( SubPst016 );
