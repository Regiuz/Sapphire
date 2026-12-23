#include "quest/QuestRoute.h"

using namespace Sapphire;

// In the Shadow of the Moon
class BanSah209 : public ScriptAPI::QuestRoute
{
public:
  BanSah209() : QuestRoute( 66934 )
  {
    step( 0, Trigger::Talk, 1005939, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Range, 4632565 ).count( Counter::AH, 4, 1 ).ambush( 9, { 4632577 } );
    step( 1, Trigger::Range, 4632566 ).count( Counter::AH, 4, 2 ).ambush( 10, { 4632578 } );
    step( 1, Trigger::Range, 4632567 ).count( Counter::AH, 4, 3 ).ambush( 11, { 4632579 } );
    step( 1, Trigger::Range, 4632568 ).count( Counter::AH, 4, 4 ).ambush( 12, { 4632703 } );
    step( 1, Trigger::Range, 4632569 ).count( Counter::AH, 4, 5 ).ambush( 13, { 4632704 } );
    step( 1, Trigger::Range, 4632570 ).count( Counter::AH, 4, 6 ).ambush( 14, { 4632705 } );
    step( 1, Trigger::Talk, 1005946, { dialogue( 14 ), dialogue( 15, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).travel( 138, 4629125, true );
    step( SeqFinish, Trigger::Talk, 1005939, { rewards( 23 ) } );
  }
};

EXPOSE_SCRIPT( BanSah209 );
