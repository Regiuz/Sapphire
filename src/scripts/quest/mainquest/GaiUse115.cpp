#include "quest/QuestRoute.h"

using namespace Sapphire;

// Hail to the King, Kupo
class GaiUse115 : public ScriptAPI::QuestRoute
{
public:
  GaiUse115() : QuestRoute( 66725 )
  {
    step( 0, Trigger::Talk, 1000168, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1000460, { prompt( 7 ) } ).travel( 205, 3877982, true );
    step( 1, Trigger::Talk, 1003027, { dialogue( 2, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( SeqFinish, Trigger::Talk, 1000692, { rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse115 );
