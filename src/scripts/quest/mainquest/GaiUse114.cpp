#include "quest/QuestRoute.h"

using namespace Sapphire;

// It's Possibly a Primal
class GaiUse114 : public ScriptAPI::QuestRoute
{
public:
  GaiUse114() : QuestRoute( 66724 )
  {
    step( 0, Trigger::Talk, 1003785, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006693, { dialogue( 2 ) } );
    step( SeqFinish, Trigger::Talk, 1000168, { rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse114 );
