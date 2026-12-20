#include "quest/QuestRoute.h"

using namespace Sapphire;

// Mona Lisa Smile
class GaiUsb303 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb303() : QuestRoute( 66380 )
  {
    step( 0, Trigger::Talk, 1006307, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006310, { dialogue( 2 ) } );
    step( SeqFinish, Trigger::Talk, 1006307, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb303 );
