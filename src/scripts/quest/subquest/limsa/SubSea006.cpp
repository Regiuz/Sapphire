#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Sheepish Request
class SubSea006 : public ScriptAPI::QuestRoute
{
public:
  SubSea006() : QuestRoute( 65652 )
  {
    step( 0, Trigger::Talk, 1000959, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1003603, { dialogue( 2 ) } );
    step( 2, Trigger::Kill, 338 ).count( Counter::AL, 4 ).give( Counter::BH, 4 );
    step( SeqFinish, Trigger::Talk, 1000959, { prompt( 3 ), rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( SubSea006 );
