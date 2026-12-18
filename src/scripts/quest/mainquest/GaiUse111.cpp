#include "quest/QuestRoute.h"

using namespace Sapphire;

// Pass the Smell Hest
class GaiUse111 : public ScriptAPI::QuestRoute
{
public:
  GaiUse111() : QuestRoute( 66721 )
  {
    step( 0, Trigger::Talk, 1009158, { prompt( 0 ), dialogue( 1 ) } );
    awaitDuty( 1 );
    step( SeqFinish, Trigger::Talk, 1006530, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse111 );
