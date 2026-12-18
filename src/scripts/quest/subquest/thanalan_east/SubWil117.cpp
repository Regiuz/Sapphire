#include "quest/QuestRoute.h"

using namespace Sapphire;

// Buzzing at Church
class SubWil117 : public ScriptAPI::QuestRoute
{
public:
  SubWil117() : QuestRoute( 66162 )
  {
    step( 0, Trigger::Talk, 1003946, { prompt( 0 ) } );
    step( 1, Trigger::Kill, 41 ).when( 1199 ).count( Counter::AL, 5 );
    step( SeqFinish, Trigger::Talk, 1003946, { rewards( 1 ) } );
  }
};

EXPOSE_SCRIPT( SubWil117 );
