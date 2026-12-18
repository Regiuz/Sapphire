#include "quest/QuestRoute.h"

using namespace Sapphire;

// Onwards and Upwards
class HeaVna111 : public ScriptAPI::QuestRoute
{
public:
  HeaVna111() : QuestRoute( 67126 )
  {
    step( 0, Trigger::Talk, 1012329, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1012353, { prompt( 3 ) } ).travel( 401, 5858677 );
    step( 2, Trigger::Territory, 401, { dialogue( 6, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( 2, Trigger::Talk, 1012353, { prompt( 7 ) } ).travel( 401, 5858677, true );
    step( 3, Trigger::Talk, 1012351, { dialogue( 10 ) } );
    step( SeqFinish, Trigger::Talk, 1011952, { rewards( 12 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna111 );
