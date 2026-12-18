#include "quest/QuestRoute.h"

using namespace Sapphire;

// All Due Respect
class GaiUse209 : public ScriptAPI::QuestRoute
{
public:
  GaiUse209() : QuestRoute( 66889 )
  {
    step( 0, Trigger::Talk, 1008623, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006530, { dialogue( 5 ) } );
    step( 2, Trigger::Talk, 1008659, { dialogue( 9 ) } );
    step( SeqFinish, Trigger::Talk, 1008547, { rewards( 12 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse209 );
