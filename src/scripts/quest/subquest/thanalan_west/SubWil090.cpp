#include "quest/QuestRoute.h"

using namespace Sapphire;

// For Their Eyes Only
class SubWil090 : public ScriptAPI::QuestRoute
{
public:
  SubWil090() : QuestRoute( 65875 )
  {
    step( 0, Trigger::Talk, 1002056, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 172 ).when( 305 ).count( Counter::BH, 4 ).give( Counter::BH, 4 );
    step( SeqFinish, Trigger::Talk, 1002056, { prompt( 2 ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( SubWil090 );
