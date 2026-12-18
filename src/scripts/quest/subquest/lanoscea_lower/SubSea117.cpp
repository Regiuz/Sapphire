#include "quest/QuestRoute.h"

using namespace Sapphire;

// Victory in Peril
class SubSea117 : public ScriptAPI::QuestRoute
{
public:
  SubSea117() : QuestRoute( 65950 )
  {
    step( 0, Trigger::Talk, 1002237, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1002229, { dialogue( 1 ) } ).count( Counter::AH, 2, 1 );
    step( 1, Trigger::Talk, 1002240, { dialogue( 2 ) } ).count( Counter::AH, 2, 2 );
    step( 2, Trigger::Talk, 1002651, { dialogue( 3 ) } );
    step( 3, Trigger::Talk, 1002237, { dialogue( 7 ) } );
    step( 4, Trigger::Talk, 1002238, { prompt( 4 ) } ).challenge( 24 );
    step( SeqFinish, Trigger::Talk, 1002237, { rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( SubSea117 );
