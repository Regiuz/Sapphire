#include "quest/QuestRoute.h"

using namespace Sapphire;

// Breaking into Hives
class HeaVna314 : public ScriptAPI::QuestRoute
{
public:
  HeaVna314() : QuestRoute( 67151 )
  {
    step( 0, Trigger::Talk, 1013582, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1012639, { dialogue( 4 ) } ).ambush( 1, { 5864397, 5864398, 5864402, 5864403 } );
    step( 2, Trigger::Talk, 1013192, { dialogue( 13 ) } );
    step( 3, Trigger::Range, 5864410 ).ambush( 1, { 5864404, 5864405, 5864406, 5864407, 5864408, 5864409 } );
    step( SeqFinish, Trigger::Talk, 2006423, { rewards( 30 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna314 );
