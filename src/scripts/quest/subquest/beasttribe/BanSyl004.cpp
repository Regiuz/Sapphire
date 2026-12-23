#include "quest/QuestRoute.h"

using namespace Sapphire;

// Idle Hands
class BanSyl004 : public ScriptAPI::QuestRoute
{
public:
  BanSyl004() : QuestRoute( 66791 )
  {
    step( 0, Trigger::Talk, 1005564, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1000277, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1005572, { dialogue( 5 ) } ).interact( 35 ).ambush( 1, { 4497834 } ).guardedBy( 4576917 );
    step( 3, Trigger::Talk, 1005564, { dialogue( 8 ), dialogue( 10, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 4, Trigger::Talk, 1005577, { dialogue( 13 ) } );
    step( SeqFinish, Trigger::Talk, 1005564, { rewards( 12 ) } );
  }
};

EXPOSE_SCRIPT( BanSyl004 );
