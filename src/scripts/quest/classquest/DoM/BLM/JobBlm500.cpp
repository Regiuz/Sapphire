#include "quest/QuestRoute.h"

using namespace Sapphire;

// Always Bet on Black
class JobBlm500 : public ScriptAPI::QuestRoute
{
public:
  JobBlm500() : QuestRoute( 66614 )
  {
    step( 0, Trigger::Talk, 1006753, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006752, { dialogue( 2 ) } );
    step( 2, Trigger::Range, 4308958, { prompt( 6 ) } ).challenge( 74 );
    step( 3, Trigger::Talk, 1007871, { dialogue( 16 ) } ).count( Counter::AL, 3, 1 );
    step( 3, Trigger::Talk, 1007872, { dialogue( 17 ) } ).count( Counter::AL, 3, 2 );
    step( 3, Trigger::Talk, 1007873, { dialogue( 18 ) } ).count( Counter::AL, 3, 3 );
    step( SeqFinish, Trigger::Talk, 1006753, { rewards( 19 ) } );
  }
};

EXPOSE_SCRIPT( JobBlm500 );
