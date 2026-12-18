#include "quest/QuestRoute.h"

using namespace Sapphire;

// An Engineering Enterprise
class HeaVna601 : public ScriptAPI::QuestRoute
{
public:
  HeaVna601() : QuestRoute( 67186 )
  {
    step( 0, Trigger::Talk, 1013112, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1011223, { prompt( 8 ) } ).travel( 428, 5861351, true );
    step( 1, Trigger::Talk, 1013183, { dialogue( 7, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( SeqFinish, Trigger::Talk, 1013162, { rewards( 16 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna601 );
