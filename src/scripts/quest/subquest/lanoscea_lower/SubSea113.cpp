#include "quest/QuestRoute.h"

using namespace Sapphire;

// Nailed It
class SubSea113 : public ScriptAPI::QuestRoute
{
public:
  SubSea113() : QuestRoute( 65946 )
  {
    step( 0, Trigger::Talk, 1002454, { prompt( 0 ) } );
    step( 1, Trigger::Kill, 135 ).count( Counter::AL, 3 ).give( Counter::BH, 3 );
    step( SeqFinish, Trigger::Talk, 1002454, { prompt( 2 ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( SubSea113 );
