#include "quest/QuestRoute.h"

using namespace Sapphire;

// Steaking Claims
class SubWil121 : public ScriptAPI::QuestRoute
{
public:
  SubWil121() : QuestRoute( 66167 )
  {
    step( 0, Trigger::Talk, 1003932, { prompt( 0 ) } );
    step( 1, Trigger::Kill, 206 ).when( 306 ).count( Counter::AL, 5 ).give( Counter::BH, 5 );
    step( SeqFinish, Trigger::Talk, 1003939, { prompt( 1 ), rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( SubWil121 );
