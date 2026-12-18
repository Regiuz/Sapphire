#include "quest/QuestRoute.h"

using namespace Sapphire;

// Ready to Fly
class HeaVna332 : public ScriptAPI::QuestRoute
{
public:
  HeaVna332() : QuestRoute( 67169 )
  {
    step( 0, Trigger::Talk, 1012733, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1012717, { dialogue( 3 ) } );
    step( 2, Trigger::Talk, 1012744, { dialogue( 8 ) } );
    step( 3, Trigger::Talk, 1011223, { prompt( 12 ), dialogue( 13, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( SeqFinish, Trigger::Talk, 1012589, { rewards( 17 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna332 );
