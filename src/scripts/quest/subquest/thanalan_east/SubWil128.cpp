#include "quest/QuestRoute.h"

using namespace Sapphire;

// Dead Bodies Everywhere
class SubWil128 : public ScriptAPI::QuestRoute
{
public:
  SubWil128() : QuestRoute( 66178 )
  {
    step( 0, Trigger::Talk, 1003936, { prompt( 0 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 2001438 ).interact( 15 ).count( Counter::AL, 6, 1 ).give( Counter::BH, 6 );
    step( 1, Trigger::Talk, 2001439 ).interact( 15 ).count( Counter::AL, 6, 2 ).give( Counter::BH, 6 );
    step( 1, Trigger::Talk, 2001440 ).interact( 15 ).count( Counter::AL, 6, 3 ).give( Counter::BH, 6 );
    step( 1, Trigger::Talk, 2001441 ).interact( 15 ).count( Counter::AL, 6, 4 ).give( Counter::BH, 6 );
    step( 1, Trigger::Talk, 2001444 ).interact( 15 ).count( Counter::AL, 6, 5 ).give( Counter::BH, 6 );
    step( 1, Trigger::Talk, 2001445 ).interact( 15 ).count( Counter::AL, 6, 6 ).give( Counter::BH, 6 );
    step( SeqFinish, Trigger::Talk, 1003936, { prompt( 19 ), rewards( 20 ) } );
  }
};

EXPOSE_SCRIPT( SubWil128 );
