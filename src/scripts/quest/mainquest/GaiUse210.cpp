#include "quest/QuestRoute.h"

using namespace Sapphire;

// Full Belly, Happy Heart
class GaiUse210 : public ScriptAPI::QuestRoute
{
public:
  GaiUse210() : QuestRoute( 66890 )
  {
    step( 0, Trigger::Talk, 1008554, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1008559, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 2003574 ).interact( 45 ).count( Counter::AL, 2, 1 );
    step( 2, Trigger::Talk, 2003575 ).interact( 45 ).count( Counter::AL, 2, 2 );
    step( 3, Trigger::Talk, 1006950, { dialogue( 9 ) } );
    step( 4, Trigger::Talk, 2003576 ).interact( 45 ).count( Counter::AL, 3, 1 );
    step( 4, Trigger::Talk, 2003577 ).interact( 45 ).count( Counter::AL, 3, 2 );
    step( 4, Trigger::Talk, 2003578 ).interact( 45 ).count( Counter::AL, 3, 3 );
    step( SeqFinish, Trigger::Talk, 1008663, { prompt( 18 ), rewards( 19 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse210 );
