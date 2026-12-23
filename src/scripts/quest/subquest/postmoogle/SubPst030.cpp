#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Little Postmoogle That Could
class SubPst030 : public ScriptAPI::QuestRoute
{
public:
  SubPst030() : QuestRoute( 65898 )
  {
    step( 0, Trigger::Talk, 1009153, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1006751, { prompt( 2 ), dialogue( 3 ) } );
    step( 2, Trigger::Emote, 1010813, { dialogue( 6 ) } ).when( 34 );
    step( 3, Trigger::Emote, 1010814, { dialogue( 10 ) } ).when( 6 );
    step( 4, Trigger::Talk, 1010815, { dialogue( 13 ) } );
    step( 5, Trigger::Talk, 1010816, { dialogue( 15 ) } );
    step( 6, Trigger::Talk, 1010818, { dialogue( 19 ) } );
    step( 7, Trigger::Talk, 1010819, { dialogue( 21, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( SeqFinish, Trigger::Talk, 1010822, { rewards( 22, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( SubPst030 );
