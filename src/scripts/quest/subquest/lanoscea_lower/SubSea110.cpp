#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Bridge Too Full
class SubSea110 : public ScriptAPI::QuestRoute
{
public:
  SubSea110() : QuestRoute( 65943 )
  {
    step( 0, Trigger::Talk, 1002231, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1002447, { dialogue( 1 ) } );
    step( 2, Trigger::Emote, 1002449, { dialogue( 14 ) } ).when( 35 ).count( Counter::AL, 2, 1 );
    step( 2, Trigger::Emote, 1002450, { dialogue( 17 ) } ).when( 35 ).count( Counter::AL, 2, 2 );
    step( 3, Trigger::Talk, 1002447, { dialogue( 33 ) } );
    step( SeqFinish, Trigger::Talk, 1002231, { rewards( 46 ) } );
  }
};

EXPOSE_SCRIPT( SubSea110 );
