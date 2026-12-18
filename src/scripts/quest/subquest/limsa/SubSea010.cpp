#include "quest/QuestRoute.h"

using namespace Sapphire;

// I Stay the Streetlight
class SubSea010 : public ScriptAPI::QuestRoute
{
public:
  SubSea010() : QuestRoute( 65656 )
  {
    step( 0, Trigger::Talk, 1002434, { prompt( 0 ) } ).give( Counter::BH, 7 );
    step( 1, Trigger::UseItem, 2001578 ).count( Counter::AL, 7, 1 ).give( Counter::BH, 7 );
    step( 1, Trigger::UseItem, 2001572 ).count( Counter::AL, 7, 2 ).give( Counter::BH, 7 );
    step( 1, Trigger::UseItem, 2001573 ).count( Counter::AL, 7, 3 ).give( Counter::BH, 7 );
    step( 1, Trigger::UseItem, 2001574 ).count( Counter::AL, 7, 4 ).give( Counter::BH, 7 );
    step( 1, Trigger::UseItem, 2001575 ).count( Counter::AL, 7, 5 ).give( Counter::BH, 7 );
    step( 1, Trigger::UseItem, 2001576 ).count( Counter::AL, 7, 6 ).give( Counter::BH, 7 );
    step( 1, Trigger::UseItem, 2001577 ).count( Counter::AL, 7, 7 ).give( Counter::BH, 7 );
    step( SeqFinish, Trigger::Talk, 1000857, { rewards( 16 ) } );
  }
};

EXPOSE_SCRIPT( SubSea010 );
