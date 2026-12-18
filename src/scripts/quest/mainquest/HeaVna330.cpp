#include "quest/QuestRoute.h"

using namespace Sapphire;

// Awakening in Ul'dah
class HeaVna330 : public ScriptAPI::QuestRoute
{
public:
  HeaVna330() : QuestRoute( 67167 )
  {
    step( 0, Trigger::Talk, 1012729, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1001821, { dialogue( 3 ), dialogue( 4, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( SeqFinish, Trigger::Talk, 1012731, { rewards( 7 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna330 );
