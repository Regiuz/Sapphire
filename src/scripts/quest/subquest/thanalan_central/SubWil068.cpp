#include "quest/QuestRoute.h"

using namespace Sapphire;

// Listen to Your Fish
class SubWil068 : public ScriptAPI::QuestRoute
{
public:
  SubWil068() : QuestRoute( 65858 )
  {
    step( 0, Trigger::Talk, 1001457, { prompt( 0 ) } );
    step( 1, Trigger::Kill, 302 ).count( Counter::AL, 4 ).give( Counter::BH, 4 );
    step( SeqFinish, Trigger::Talk, 1001460, { prompt( 2 ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( SubWil068 );
