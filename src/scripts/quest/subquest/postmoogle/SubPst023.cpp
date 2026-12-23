#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Qiqirn Always Pays His Debts
class SubPst023 : public ScriptAPI::QuestRoute
{
public:
  SubPst023() : QuestRoute( 65779 )
  {
    step( 0, Trigger::Talk, 1009153, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1001787, { prompt( 2 ), dialogue( 3 ) } );
    step( 2, Trigger::Talk, 1005249, { dialogue( 5 ) } );
    step( 3, Trigger::Talk, 1010434, { dialogue( 7 ) } );
    step( 4, Trigger::Talk, 1010435, { dialogue( 11 ) } ).ambush( 1, { 5120307, 5120308 } );
    step( 5, Trigger::Talk, 1010437, { dialogue( 18 ) } );
    step( 6, Trigger::Talk, 1005249, { dialogue( 20 ) } );
    step( SeqFinish, Trigger::Talk, 1010438, { rewards( 21, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( SubPst023 );
