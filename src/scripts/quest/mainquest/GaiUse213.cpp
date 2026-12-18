#include "quest/QuestRoute.h"

using namespace Sapphire;

// Fireworks and Fish Don't Mix
class GaiUse213 : public ScriptAPI::QuestRoute
{
public:
  GaiUse213() : QuestRoute( 66893 )
  {
    step( 0, Trigger::Talk, 1006614, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006616, { dialogue( 2 ) } );
    step( 2, Trigger::UseItem, 2003588 ).count( Counter::AL, 5, 1 ).ambush( 1, { 4628560 } );
    step( 2, Trigger::UseItem, 2003589 ).count( Counter::AL, 5, 2 );
    step( 2, Trigger::UseItem, 2003585 ).count( Counter::AL, 5, 3 ).ambush( 2, { 4628559 } );
    step( 2, Trigger::UseItem, 2003586 ).count( Counter::AL, 5, 4 ).ambush( 3, { 4628566 } );
    step( 2, Trigger::UseItem, 2003587 ).count( Counter::AL, 5, 5 ).ambush( 4, { 4628567, 4628568 } );
    step( SeqFinish, Trigger::Talk, 1006614, { rewards( 24 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse213 );
