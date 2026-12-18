#include "quest/QuestRoute.h"

using namespace Sapphire;

// At the End of Our Hope
class HeaVna109 : public ScriptAPI::QuestRoute
{
public:
  HeaVna109() : QuestRoute( 67124 )
  {
    step( 0, Trigger::Talk, 1012344, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2005408, { prompt( 3 ) } ).interact( 1 ).challenge( 111 );
    step( 2, Trigger::Territory, 397, { dialogue( 8, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( SeqFinish, Trigger::Talk, 1012348, { rewards( 10 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna109 );
