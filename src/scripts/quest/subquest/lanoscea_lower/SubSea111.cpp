#include "quest/QuestRoute.h"

using namespace Sapphire;

// What Counts
class SubSea111 : public ScriptAPI::QuestRoute
{
public:
  SubSea111() : QuestRoute( 65944 )
  {
    step( 0, Trigger::Talk, 1002232, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1002234, { dialogue( 1 ) } ).count( Counter::AL, 1, 1 );
    step( 1, Trigger::Talk, 1002235, { dialogue( 2 ) } ).count( Counter::BH, 1, 2 );
    step( 1, Trigger::Talk, 2000760 ).interact( 15 ).count( Counter::BL, 3, 3 );
    step( 1, Trigger::Talk, 2000764 ).interact( 15 ).count( Counter::BL, 3, 4 );
    step( 1, Trigger::Talk, 2000765 ).interact( 15 ).count( Counter::BL, 3, 5 );
    step( 1, Trigger::Talk, 2000761 ).interact( 15 ).count( Counter::CH, 1, 6 );
    step( SeqFinish, Trigger::Talk, 1002232, { rewards( 7 ) } );
  }
};

EXPOSE_SCRIPT( SubSea111 );
