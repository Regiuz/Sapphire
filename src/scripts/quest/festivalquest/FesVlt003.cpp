#include "quest/QuestRoute.h"

using namespace Sapphire;

// Right Here Waiting
class FesVlt003 : public ScriptAPI::QuestRoute
{
public:
  FesVlt003() : QuestRoute( 66835 )
  {
    step( 0, Trigger::Talk, 1005591, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1000272, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1005599, { dialogue( 3 ) } ).count( Counter::AL, 3, 1 );
    step( 2, Trigger::Talk, 1005604, { dialogue( 5 ) } ).count( Counter::AL, 3, 2 );
    step( 2, Trigger::Talk, 1005605, { dialogue( 7 ) } ).count( Counter::AL, 3, 3 );
    step( 3, Trigger::Talk, 1000272, { dialogue( 9 ) } );
    step( 4, Trigger::Talk, 1005601, { dialogue( 11 ) } ).give( Counter::BH, 1 );
    step( 5, Trigger::Talk, 1000272, { dialogue( 13 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1005600, { rewards( 16 ) } );
  }
};

EXPOSE_SCRIPT( FesVlt003 );
