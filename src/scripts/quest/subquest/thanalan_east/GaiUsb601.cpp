#include "quest/QuestRoute.h"

using namespace Sapphire;

// He Who Waited Behind
class GaiUsb601 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb601() : QuestRoute( 66419 )
  {
    step( 0, Trigger::Talk, 1006355, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1002780, { dialogue( 2 ) } );
    step( SeqFinish, Trigger::Talk, 1006371, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb601 );
