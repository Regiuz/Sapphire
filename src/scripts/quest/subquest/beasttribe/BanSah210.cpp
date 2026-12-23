#include "quest/QuestRoute.h"

using namespace Sapphire;

// Learn by Destroying
class BanSah210 : public ScriptAPI::QuestRoute
{
public:
  BanSah210() : QuestRoute( 66935 )
  {
    step( 0, Trigger::Talk, 1005939, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 767 ).when( 2537 ).count( Counter::AL, 4 );
    step( 1, Trigger::Talk, 1005946, { dialogue( 2 ), dialogue( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).travel( 138, 4629130, true );
    step( SeqFinish, Trigger::Talk, 1005939, { rewards( 5 ) } );
  }
};

EXPOSE_SCRIPT( BanSah210 );
