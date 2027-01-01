#include "quest/QuestRoute.h"

using namespace Sapphire;

// By the Toe
class SubWil089 : public ScriptAPI::QuestRoute
{
public:
  SubWil089() : QuestRoute( 65873 )
  {
    step( 0, Trigger::Talk, 1002058, { prompt( 0 ) } ).give( Counter::BH, 4 );
    step( 1, Trigger::Talk, 2001374 ).count( Counter::AL, 4, 1 ).give( Counter::BH, 4 );
    step( 1, Trigger::UseItem, 2001374 ).count( Counter::AL, 4, 1 ).give( Counter::BH, 4 );
    step( 1, Trigger::Talk, 2001375 ).count( Counter::AL, 4, 2 ).give( Counter::BH, 4 );
    step( 1, Trigger::UseItem, 2001375 ).count( Counter::AL, 4, 2 ).give( Counter::BH, 4 );
    step( 1, Trigger::Talk, 2001376 ).count( Counter::AL, 4, 3 ).give( Counter::BH, 4 );
    step( 1, Trigger::UseItem, 2001376 ).count( Counter::AL, 4, 3 ).give( Counter::BH, 4 );
    step( 1, Trigger::Talk, 2001377 ).count( Counter::AL, 4, 4 ).give( Counter::BH, 4 );
    step( 1, Trigger::UseItem, 2001377 ).count( Counter::AL, 4, 4 ).give( Counter::BH, 4 );
    step( SeqFinish, Trigger::Talk, 1002064, { rewards( 13 ) } );
  }
};

EXPOSE_SCRIPT( SubWil089 );
