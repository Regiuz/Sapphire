#include "quest/QuestRoute.h"

using namespace Sapphire;

// Dream On
class SubPst003 : public ScriptAPI::QuestRoute
{
public:
  SubPst003() : QuestRoute( 67020 )
  {
    step( 0, Trigger::Talk, 1009153, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1001353, { prompt( 2 ), dialogue( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 2, Trigger::Talk, 1006357, { dialogue( 6 ) } );
    step( 3, Trigger::Talk, 1009186, { dialogue( 9, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( SeqFinish, Trigger::Talk, 1001353, { rewards( 13, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( SubPst003 );
