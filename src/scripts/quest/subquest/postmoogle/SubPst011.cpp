#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Captain of Her Heart
class SubPst011 : public ScriptAPI::QuestRoute
{
public:
  SubPst011() : QuestRoute( 67107 )
  {
    step( 0, Trigger::Talk, 1009153, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1006331, { prompt( 2 ), dialogue( 3 ) } );
    step( 2, Trigger::Talk, 1009726, { dialogue( 11 ) } ).interact( 26 ).ambush( 1, { 4950423, 4950424, 4950425 } ).guardedBy( 4951062 );
    step( 3, Trigger::Talk, 1006331, { dialogue( 18 ) } );
    step( 4, Trigger::Talk, 1009729, { dialogue( 24 ) } );
    step( 5, Trigger::Talk, 1009730, { dialogue( 30 ) } );
    step( 6, Trigger::Talk, 1009732, { dialogue( 35, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 7, Trigger::Talk, 1009753, { dialogue( 41, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( SeqFinish, Trigger::Talk, 1006331, { rewards( 47 ) } );
  }
};

EXPOSE_SCRIPT( SubPst011 );
