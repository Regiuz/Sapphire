#include "quest/QuestRoute.h"

using namespace Sapphire;

// On to the Drydocks
class SubSea109 : public ScriptAPI::QuestRoute
{
public:
  SubSea109() : QuestRoute( 65942 )
  {
    step( 0, Trigger::Talk, 1001000, { prompt( 0 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1002238, { prompt( 1 ), rewards( 100 ) } );
  }
};

EXPOSE_SCRIPT( SubSea109 );
