#include "quest/QuestRoute.h"

using namespace Sapphire;

// Rocks in a Hard Place
class SubSea059 : public ScriptAPI::QuestRoute
{
public:
  SubSea059() : QuestRoute( 66007 )
  {
    step( 0, Trigger::Talk, 1002633, { prompt( 0 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 2001272 ).interact( 2 ).give( Counter::BL, 3 );
    step( 2, Trigger::UseItem, 2001243 ).count( Counter::BH, 3, 1 ).give( Counter::BH, 3 );
    step( 2, Trigger::UseItem, 2001244 ).count( Counter::BH, 3, 2 ).give( Counter::BH, 3 );
    step( 2, Trigger::UseItem, 2001245 ).count( Counter::BH, 3, 3 ).give( Counter::BH, 3 );
    step( 2, Trigger::Talk, 2001246 ).interact( 2 ).count( Counter::AL, 3, 4 ).give( Counter::BH, 3 );
    step( 2, Trigger::Talk, 2001247 ).interact( 2 ).count( Counter::AL, 3, 5 ).give( Counter::BH, 3 );
    step( 2, Trigger::Talk, 2001248 ).interact( 2 ).count( Counter::AL, 3, 6 ).give( Counter::BH, 3 );
    step( SeqFinish, Trigger::Talk, 1002633, { rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( SubSea059 );
