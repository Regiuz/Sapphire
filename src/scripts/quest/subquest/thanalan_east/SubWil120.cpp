#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Circle of Life
class SubWil120 : public ScriptAPI::QuestRoute
{
public:
  SubWil120() : QuestRoute( 66166 )
  {
    step( 0, Trigger::Talk, 1003931, { prompt( 0 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 2001419 ).interact( 6 ).count( Counter::AL, 3, 1 ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2001428 ).interact( 6 ).count( Counter::AL, 3, 2 ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2001429 ).interact( 6 ).count( Counter::AL, 3, 3 ).give( Counter::BH, 3 );
    step( SeqFinish, Trigger::Talk, 1003931, { prompt( 10 ), rewards( 11 ) } );
  }
};

EXPOSE_SCRIPT( SubWil120 );
