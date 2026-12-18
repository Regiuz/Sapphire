#include "quest/QuestRoute.h"

using namespace Sapphire;

// There's Mythril in Them Thar Hills
class SubWil124 : public ScriptAPI::QuestRoute
{
public:
  SubWil124() : QuestRoute( 66170 )
  {
    step( 0, Trigger::Talk, 1003939, { prompt( 0 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 2001420 ).interact( 6 ).count( Counter::AL, 5, 1 ).give( Counter::BH, 5 );
    step( 1, Trigger::Talk, 2001599 ).interact( 6 ).count( Counter::AL, 5, 2 ).give( Counter::BH, 5 );
    step( 1, Trigger::Talk, 2001600 ).interact( 6 ).count( Counter::AL, 5, 3 ).give( Counter::BH, 5 );
    step( 1, Trigger::Talk, 2001601 ).interact( 6 ).count( Counter::AL, 5, 4 ).give( Counter::BH, 5 );
    step( 1, Trigger::Talk, 2001602 ).interact( 6 ).count( Counter::AL, 5, 5 ).give( Counter::BH, 5 );
    step( SeqFinish, Trigger::Talk, 1003939, { prompt( 11 ), rewards( 12 ) } );
  }
};

EXPOSE_SCRIPT( SubWil124 );
