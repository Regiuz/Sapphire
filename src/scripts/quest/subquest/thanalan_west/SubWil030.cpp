#include "quest/QuestRoute.h"

using namespace Sapphire;

// Nor Rain nor Heat nor Gloom of Night
class SubWil030 : public ScriptAPI::QuestRoute
{
public:
  SubWil030() : QuestRoute( 65758 )
  {
    step( 0, Trigger::Talk, 1001992, { prompt( 0 ) } ).give( Counter::CH, 1 );
    step( 1, Trigger::Talk, 2000738 ).interact( 2 ).count( Counter::AH, 3, 1 ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2000739 ).interact( 2 ).count( Counter::AH, 3, 2 ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2000740 ).interact( 2 ).count( Counter::AH, 3, 3 ).give( Counter::BH, 3 );
    step( SeqFinish, Trigger::Talk, 1001992, { prompt( 10 ), rewards( 11 ) } );
  }
};

EXPOSE_SCRIPT( SubWil030 );
