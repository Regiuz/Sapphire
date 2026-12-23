#include "quest/QuestRoute.h"

using namespace Sapphire;

// Of Siblings and Side-whiskers
class SubPst013 : public ScriptAPI::QuestRoute
{
public:
  SubPst013() : QuestRoute( 67109 )
  {
    step( 0, Trigger::Talk, 1009153, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1009739, { prompt( 2 ), dialogue( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1000153, { dialogue( 6 ) } ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1002299, { dialogue( 9 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1009744, { prompt( 12 ), rewards( 13, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( SubPst013 );
