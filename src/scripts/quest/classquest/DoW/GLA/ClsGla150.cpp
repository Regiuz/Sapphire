#include "quest/QuestRoute.h"

using namespace Sapphire;

// That Old Familiar Feeling
class ClsGla150 : public ScriptAPI::QuestRoute
{
public:
  ClsGla150() : QuestRoute( 65798 )
  {
    step( 0, Trigger::Talk, 1001739, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1004224, { dialogue( 1 ) } ).count( Counter::AH, 1 ).ambush( 1, { 3982631, 3982632 } );
    step( 2, Trigger::Talk, 1004224, { dialogue( 14 ) } );
    step( 3, Trigger::Talk, 1001739, { dialogue( 15 ) } );
    step( 4, Trigger::Talk, 1004091, { prompt( 40 ) } ).challenge( 20 );
    step( SeqFinish, Trigger::Talk, 1001739, { rewards( 44 ) } );
  }
};

EXPOSE_SCRIPT( ClsGla150 );
