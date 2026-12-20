#include "quest/QuestRoute.h"

using namespace Sapphire;

// In the Eyes of Gods and Men
class GaiUsb803 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb803() : QuestRoute( 66448 )
  {
    step( 0, Trigger::Talk, 1006384, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006415, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1006384, { dialogue( 3 ) } );
    step( 3, Trigger::Talk, 1006416, { prompt( 4 ) } ).challenge( 60 );
    step( 3, Trigger::Range, 4333660, { prompt( 18 ) } ).challenge( 60 );
    step( SeqFinish, Trigger::Talk, 1006384, { rewards( 19 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb803 );
