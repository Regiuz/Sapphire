#include "quest/QuestRoute.h"

using namespace Sapphire;

// Whack-a-Mole
class SubSea070 : public ScriptAPI::QuestRoute
{
public:
  SubSea070() : QuestRoute( 66018 )
  {
    step( 0, Trigger::Talk, 1002659, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 2001495 ).interact( 1 ).count( Counter::AH, 3, 1 ).ambush( 1, { 4031951 } );
    step( 1, Trigger::Talk, 2001496 ).interact( 1 ).count( Counter::AH, 3, 2 ).ambush( 2, { 4031954 } );
    step( 1, Trigger::Talk, 2001497 ).interact( 1 ).count( Counter::AH, 3, 3 ).ambush( 3, { 4031956 } );
    step( SeqFinish, Trigger::Talk, 1002659, { rewards( 7 ) } );
  }
};

EXPOSE_SCRIPT( SubSea070 );
