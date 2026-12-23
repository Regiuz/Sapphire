#include "quest/QuestRoute.h"

using namespace Sapphire;

// Honor the Fallen
class GaiUsc706 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc706() : QuestRoute( 66554 )
  {
    step( 0, Trigger::Talk, 1006594, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2002566 ).interact( 3 ).count( Counter::AL, 4, 1 ).collect( Counter::BH ).give( Counter::BH, 4 );
    step( 1, Trigger::Talk, 2002567 ).interact( 3 ).count( Counter::AL, 4, 2 ).collect( Counter::BH ).give( Counter::BH, 4 );
    step( 1, Trigger::Talk, 2002568 ).interact( 3 ).count( Counter::AL, 4, 3 ).collect( Counter::BH ).give( Counter::BH, 4 );
    step( 1, Trigger::Talk, 2002569 ).interact( 3 ).count( Counter::AL, 4, 4 ).collect( Counter::BH ).give( Counter::BH, 4 );
    step( SeqFinish, Trigger::Talk, 1006594, { prompt( 14 ), rewards( 15 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc706 );
