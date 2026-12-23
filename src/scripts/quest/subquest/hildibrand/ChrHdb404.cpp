#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Coliseum Conundrum
class ChrHdb404 : public ScriptAPI::QuestRoute
{
public:
  ChrHdb404() : QuestRoute( 65740 )
  {
    step( 0, Trigger::Talk, 1010317, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1010330, { dialogue( 6 ), dialogue( 7, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 2, Trigger::Talk, 1010772, { dialogue( 13 ) } );
    step( 3, Trigger::Talk, 1010161, { dialogue( 17 ) } );
    awaitDuty( 4 );
    step( 5, Trigger::Talk, 1010329, { dialogue( 27 ) } );
    step( SeqFinish, Trigger::Talk, 1010330, { rewards( 31, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( ChrHdb404 );
