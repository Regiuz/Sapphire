#include "quest/QuestRoute.h"

using namespace Sapphire;

// Wool's Errand
class SubSea064 : public ScriptAPI::QuestRoute
{
public:
  SubSea064() : QuestRoute( 66012 )
  {
    step( 0, Trigger::Talk, 1002571, { prompt( 0 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 2001487 ).interact( 1 ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1002652, { prompt( 3 ), rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( SubSea064 );
