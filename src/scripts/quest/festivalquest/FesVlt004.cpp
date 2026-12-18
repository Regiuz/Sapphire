#include "quest/QuestRoute.h"

using namespace Sapphire;

// Love Is a Battleground
class FesVlt004 : public ScriptAPI::QuestRoute
{
public:
  FesVlt004() : QuestRoute( 66836 )
  {
    step( 0, Trigger::Talk, 1005591, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1000919, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1000947, { dialogue( 3 ) } );
    step( 3, Trigger::Talk, 1000919, { dialogue( 4 ) } );
    step( 4, Trigger::Talk, 1005603, { dialogue( 5 ) } );
    step( 5, Trigger::Talk, 1000915, { dialogue( 6 ) } ).give( Counter::BH, 1 );
    step( 6, Trigger::Talk, 2002107, { dialogue( 8 ) } ).interact( 12 ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1000919, { prompt( 9 ), rewards( 10 ) } );
  }
};

EXPOSE_SCRIPT( FesVlt004 );
