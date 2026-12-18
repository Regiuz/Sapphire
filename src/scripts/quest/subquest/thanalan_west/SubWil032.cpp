#include "quest/QuestRoute.h"

using namespace Sapphire;

// I Believe You Can Fly
class SubWil032 : public ScriptAPI::QuestRoute
{
public:
  SubWil032() : QuestRoute( 65760 )
  {
    step( 0, Trigger::Talk, 1001992, { prompt( 0 ) } );
    step( 1, Trigger::Kill, 431 ).count( Counter::AL, 5 ).give( Counter::BH, 5 ).give( Counter::BL, 5 );
    step( SeqFinish, Trigger::Talk, 1002014, { prompt( 1 ), rewards( 100 ) } );
  }
};

EXPOSE_SCRIPT( SubWil032 );
