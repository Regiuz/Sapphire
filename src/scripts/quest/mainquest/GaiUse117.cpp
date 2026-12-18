#include "quest/QuestRoute.h"

using namespace Sapphire;

// On the Properties of Primals
class GaiUse117 : public ScriptAPI::QuestRoute
{
public:
  GaiUse117() : QuestRoute( 66727 )
  {
    step( 0, Trigger::Talk, 1006751, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1000460, { prompt( 6 ) } ).travel( 205, 3877982, true );
    step( 1, Trigger::Talk, 1003027, { dialogue( 2 ) } );
    step( SeqFinish, Trigger::Talk, 1006693, { rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse117 );
