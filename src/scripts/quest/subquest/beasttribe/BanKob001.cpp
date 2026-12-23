#include "quest/QuestRoute.h"

using namespace Sapphire;

// Highway Robbery
class BanKob001 : public ScriptAPI::QuestRoute
{
public:
  BanKob001() : QuestRoute( 66856 )
  {
    step( 0, Trigger::Talk, 1003550, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1005964, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 2003711 ).interact( 7 ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1005964, { prompt( 28 ), dialogue( 29 ) } );
    step( 4, Trigger::Talk, 1006325, { dialogue( 39, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 5, Trigger::Range, 4680709, { dialogue( 50, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 6, Trigger::Talk, 1007950, { dialogue( 57 ) } );
    step( SeqFinish, Trigger::Talk, 1005927, { rewards( 62 ) } );
  }
};

EXPOSE_SCRIPT( BanKob001 );
