#include "quest/QuestRoute.h"

using namespace Sapphire;

// Mask of Grief
class GaiUse601 : public ScriptAPI::QuestRoute
{
public:
  GaiUse601() : QuestRoute( 65906 )
  {
    step( 0, Trigger::Talk, 1010897, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1010903, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1001304, { prompt( 4 ), dialogue( 5 ) } );
    step( 3, Trigger::Talk, 1010929, { prompt( 6 ), dialogue( 7 ) } );
    step( SeqFinish, Trigger::Talk, 1010930, { dialogue( 8, HIDE_HOTBAR | CONDITION_CUTSCENE ), rewards( 9 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse601 );
