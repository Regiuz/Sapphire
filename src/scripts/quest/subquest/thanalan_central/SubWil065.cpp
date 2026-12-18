#include "quest/QuestRoute.h"

using namespace Sapphire;

// In the Court of the Rat King
class SubWil065 : public ScriptAPI::QuestRoute
{
public:
  SubWil065() : QuestRoute( 65844 )
  {
    step( 0, Trigger::Talk, 1001439, { prompt( 0 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 2000300 ).interact( 1 ).count( Counter::AL, 3, 1 ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2000753 ).interact( 1 ).count( Counter::AL, 3, 2 ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2000754 ).interact( 1 ).count( Counter::AL, 3, 3 ).give( Counter::BH, 3 );
    step( SeqFinish, Trigger::Talk, 1001439, { prompt( 10 ), rewards( 11 ) } );
  }
};

EXPOSE_SCRIPT( SubWil065 );
