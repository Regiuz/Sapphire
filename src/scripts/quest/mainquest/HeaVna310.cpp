#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Trine Towers
class HeaVna310 : public ScriptAPI::QuestRoute
{
public:
  HeaVna310() : QuestRoute( 67147 )
  {
    step( 0, Trigger::Talk, 1012619, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1012622, { dialogue( 4 ) } );
    step( 2, Trigger::Range, 5864385 ).ambush( 1, { 5864387, 5864388, 5864389, 5930379 } );
    step( 3, Trigger::Range, 5864386 ).ambush( 1, { 5864390, 5864391, 5864392, 5864393 } );
    step( SeqFinish, Trigger::Talk, 1012625, { dialogue( 20, HIDE_HOTBAR | CONDITION_CUTSCENE ), rewards( 21 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna310 );
