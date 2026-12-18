#include "quest/QuestRoute.h"

using namespace Sapphire;

// Hest of the Best
class GaiUse110 : public ScriptAPI::QuestRoute
{
public:
  GaiUse110() : QuestRoute( 66720 )
  {
    step( 0, Trigger::Talk, 1009158, { prompt( 0 ), dialogue( 1 ) } );
    awaitDuty( 1 );
    step( SeqFinish, Trigger::Talk, 1006530, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse110 );
