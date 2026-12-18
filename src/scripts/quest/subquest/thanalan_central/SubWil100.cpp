#include "quest/QuestRoute.h"

using namespace Sapphire;

// Fringe Benefits
class SubWil100 : public ScriptAPI::QuestRoute
{
public:
  SubWil100() : QuestRoute( 66109 )
  {
    step( 0, Trigger::Talk, 1001484, { prompt( 0 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 2001378 ).interact( 6 ).count( Counter::AL, 3, 1 ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2001379 ).interact( 6 ).count( Counter::AL, 3, 2 ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2001380 ).interact( 6 ).count( Counter::AL, 3, 3 ).give( Counter::BH, 3 );
    step( SeqFinish, Trigger::Talk, 1001484, { prompt( 10 ), rewards( 11 ) } );
  }
};

EXPOSE_SCRIPT( SubWil100 );
