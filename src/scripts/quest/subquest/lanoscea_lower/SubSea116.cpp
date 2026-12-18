#include "quest/QuestRoute.h"

using namespace Sapphire;

// Do Angry Pirates Dream
class SubSea116 : public ScriptAPI::QuestRoute
{
public:
  SubSea116() : QuestRoute( 65949 )
  {
    step( 0, Trigger::Talk, 1002238, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1002237, { dialogue( 1 ) } );
    step( 2, Trigger::Talk, 1002240, { dialogue( 2 ) } );
    step( 3, Trigger::Talk, 1002463, { dialogue( 3 ), dialogue( 4 ), dialogue( 5 ) } ).count( Counter::AH, 1 );
    step( SeqFinish, Trigger::Talk, 1002237, { rewards( 12 ) } );
  }
};

EXPOSE_SCRIPT( SubSea116 );
