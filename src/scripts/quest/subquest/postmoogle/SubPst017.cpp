#include "quest/QuestRoute.h"

using namespace Sapphire;

// Duel Personalities
class SubPst017 : public ScriptAPI::QuestRoute
{
public:
  SubPst017() : QuestRoute( 67113 )
  {
    step( 0, Trigger::Talk, 1009153, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1010419, { prompt( 2 ), dialogue( 3 ) } );
    step( 2, Trigger::Talk, 1010420, { dialogue( 5 ) } );
    step( 3, Trigger::Talk, 1010423, { dialogue( 7, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 4, Trigger::Talk, 1002433, { dialogue( 9 ) } );
    step( 5, Trigger::Talk, 1010423, { dialogue( 12 ) } );
    step( 6, Trigger::Talk, 1010424, { dialogue( 16, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 7, Trigger::Talk, 1000857, { dialogue( 18 ) } );
    step( 8, Trigger::Talk, 1010424, { dialogue( 21 ) } );
    step( SeqFinish, Trigger::Talk, 1010521, { rewards( 24, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( SubPst017 );
