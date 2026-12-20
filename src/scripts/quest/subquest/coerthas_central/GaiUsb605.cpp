#include "quest/QuestRoute.h"

using namespace Sapphire;

// Men of Honor
class GaiUsb605 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb605() : QuestRoute( 66423 )
  {
    step( 0, Trigger::Talk, 1006378, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006379, { dialogue( 3 ) } );
    step( 2, Trigger::Talk, 1006378, { dialogue( 4 ) } );
    step( SeqFinish, Trigger::Talk, 1006380, { rewards( 5 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb605 );
