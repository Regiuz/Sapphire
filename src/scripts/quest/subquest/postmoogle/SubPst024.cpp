#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Hazy Professor
class SubPst024 : public ScriptAPI::QuestRoute
{
public:
  SubPst024() : QuestRoute( 65780 )
  {
    step( 0, Trigger::Talk, 1009153, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1006493, { prompt( 2 ), dialogue( 3 ) } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 2004864, { dialogue( 7, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2004864, { dialogue( 8, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).interact( 1 );
    step( 3, Trigger::Talk, 2004877, { dialogue( 13 ) } ).interact( 1 );
    step( 4, Trigger::Talk, 1006493, { dialogue( 19 ) } );
    step( 5, Trigger::Talk, 2004866 ).interact( 1 ).give( Counter::BH, 1 );
    step( 6, Trigger::Talk, 1006495, { dialogue( 29 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 7, Trigger::Talk, 2004868, { dialogue( 37, NONE ) } ).withoutProgress();
    step( 7, Trigger::UseItem, 2004868, { dialogue( 38 ) } ).interact( 1 ).give( Counter::BH, 1 );
    step( 8, Trigger::Talk, 2004869, { dialogue( 47, NONE ) } ).withoutProgress();
    step( 8, Trigger::UseItem, 2004869, { dialogue( 48 ) } ).interact( 1 ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1010377, { prompt( 57 ), rewards( 58, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( SubPst024 );
