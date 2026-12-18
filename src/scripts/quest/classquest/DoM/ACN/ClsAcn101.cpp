#include "quest/QuestRoute.h"

using namespace Sapphire;

// Tactical Planning
class ClsAcn101 : public ScriptAPI::QuestRoute
{
public:
  ClsAcn101() : QuestRoute( 65993 )
  {
    step( 0, Trigger::Talk, 1000909, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 22 ).when( 400 ).count( Counter::AL, 3 );
    step( 1, Trigger::Kill, 138 ).when( 399 ).count( Counter::BH, 3 );
    step( 2, Trigger::Talk, 1000909, { dialogue( 2 ) } );
    step( 3, Trigger::Talk, 1005199, { dialogue( 3 ) } );
    step( 4, Trigger::Talk, 1005200, { prompt( 4 ) } ).challenge( 50 );
    step( 5, Trigger::Talk, 1005201, { dialogue( 12 ) } );
    step( SeqFinish, Trigger::Talk, 1000909, { rewards( 18 ) } );
  }
};

EXPOSE_SCRIPT( ClsAcn101 );
