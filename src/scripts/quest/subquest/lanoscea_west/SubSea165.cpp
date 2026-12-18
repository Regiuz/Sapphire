#include "quest/QuestRoute.h"

using namespace Sapphire;

// Scythe Extra Large
class SubSea165 : public ScriptAPI::QuestRoute
{
public:
  SubSea165() : QuestRoute( 66687 )
  {
    step( 0, Trigger::Talk, 1003475, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 397 ).when( 644 ).count( Counter::AL, 4 );
    step( 2, Trigger::Talk, 1003475, { dialogue( 2 ) } );
    step( SeqFinish, Trigger::Talk, 1006614, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( SubSea165 );
