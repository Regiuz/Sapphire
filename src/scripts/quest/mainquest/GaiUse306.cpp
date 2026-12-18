#include "quest/QuestRoute.h"

using namespace Sapphire;

// Stories We Tell
class GaiUse306 : public ScriptAPI::QuestRoute
{
public:
  GaiUse306() : QuestRoute( 66983 )
  {
    step( 0, Trigger::Talk, 1009057, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1008579, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse306 );
