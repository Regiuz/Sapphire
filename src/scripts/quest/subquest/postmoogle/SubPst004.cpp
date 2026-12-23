#include "quest/QuestRoute.h"

using namespace Sapphire;

// Thwack-a-Mole
class SubPst004 : public ScriptAPI::QuestRoute
{
public:
  SubPst004() : QuestRoute( 67021 )
  {
    step( 0, Trigger::Talk, 1009153, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1006261, { prompt( 2 ), dialogue( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 2, Trigger::Talk, 1001455, { dialogue( 6 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 3, Trigger::Talk, 2004276, { dialogue( 11, NONE ) } ).withoutProgress();
    step( 3, Trigger::UseItem, 2004276, { dialogue( 12 ) } ).interact( 1 ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 2004277, { dialogue( 18, NONE ) } ).withoutProgress();
    step( 4, Trigger::UseItem, 2004277, { dialogue( 19 ) } ).interact( 1 ).ambush( 1, { 4745301 } );
    step( 5, Trigger::Talk, 1009187 ).interact( 1 ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006261, { prompt( 36 ), rewards( 38, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( SubPst004 );
