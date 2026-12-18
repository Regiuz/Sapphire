#include "quest/QuestRoute.h"

using namespace Sapphire;

// Flour Power
class SubSea065 : public ScriptAPI::QuestRoute
{
public:
  SubSea065() : QuestRoute( 66013 )
  {
    step( 0, Trigger::Talk, 1002652, { prompt( 0 ) } );
    step( 1, Trigger::Kill, 5 ).count( Counter::AL, 4 ).give( Counter::BH, 4 );
    step( SeqFinish, Trigger::Talk, 1002591, { prompt( 1 ), rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( SubSea065 );
