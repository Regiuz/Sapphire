#include "quest/QuestRoute.h"

using namespace Sapphire;

// All Dogs Go to Hell
class SubWil116 : public ScriptAPI::QuestRoute
{
public:
  SubWil116() : QuestRoute( 66161 )
  {
    step( 0, Trigger::Talk, 1003932, { prompt( 0 ) } );
    step( 1, Trigger::Kill, 138 ).when( 302 ).count( Counter::AL, 7 );
    step( SeqFinish, Trigger::Talk, 1003932, { rewards( 1 ) } );
  }
};

EXPOSE_SCRIPT( SubWil116 );
