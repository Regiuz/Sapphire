#include "quest/QuestRoute.h"

using namespace Sapphire;

// Sea Scraps
class BanSah308 : public ScriptAPI::QuestRoute
{
public:
  BanSah308() : QuestRoute( 66943 )
  {
    step( 0, Trigger::Talk, 1005940, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1008912, { dialogue( 3 ) } ).count( Counter::AL, 4, 1 ).interact( 34 );
    step( 1, Trigger::Talk, 1008913, { dialogue( 5 ) } ).count( Counter::AL, 4, 2 ).interact( 34 );
    step( 1, Trigger::Talk, 1008914, { dialogue( 7 ) } ).count( Counter::AL, 4, 3 ).interact( 34 );
    step( 1, Trigger::Talk, 1008915, { dialogue( 9 ) } ).count( Counter::AL, 4, 4 ).interact( 34 );
    step( 1, Trigger::Talk, 1005946, { dialogue( 10 ), dialogue( 11, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).travel( 138, 4629133, true );
    step( SeqFinish, Trigger::Talk, 1005940, { rewards( 13 ) } );
  }
};

EXPOSE_SCRIPT( BanSah308 );
