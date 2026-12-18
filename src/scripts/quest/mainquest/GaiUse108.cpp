#include "quest/QuestRoute.h"

using namespace Sapphire;

// Rock-solid Protection
class GaiUse108 : public ScriptAPI::QuestRoute
{
public:
  GaiUse108() : QuestRoute( 66718 )
  {
    step( 0, Trigger::Talk, 1006530, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006220, { dialogue( 2 ) } );
    awaitDuty( 2 );
    step( SeqFinish, Trigger::Talk, 1006530, { prompt( 5 ), rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse108 );
