#include "quest/QuestRoute.h"

using namespace Sapphire;

// An Unexpected Journey
class JobBlm520 : public ScriptAPI::QuestRoute
{
public:
  JobBlm520() : QuestRoute( 67215 )
  {
    step( 0, Trigger::Talk, 1006752, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006753, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1013044, { dialogue( 4 ) } );
    step( 3, Trigger::Talk, 1006753, { dialogue( 6 ) } );
    step( SeqFinish, Trigger::Talk, 1006752, { rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( JobBlm520 );
