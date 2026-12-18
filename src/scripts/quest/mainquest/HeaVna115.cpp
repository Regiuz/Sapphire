#include "quest/QuestRoute.h"

using namespace Sapphire;

// Hope Springs Eternal
class HeaVna115 : public ScriptAPI::QuestRoute
{
public:
  HeaVna115() : QuestRoute( 67130 )
  {
    step( 0, Trigger::Talk, 1012060, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1011952, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1012354, { dialogue( 6 ) } );
    step( 3, Trigger::Talk, 1012363, { dialogue( 9 ) } );
    step( 4, Trigger::Talk, 2005412, { dialogue( 13 ) } ).interact( 55 );
    step( SeqFinish, Trigger::Talk, 1012364, { prompt( 28 ), rewards( 29 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna115 );
