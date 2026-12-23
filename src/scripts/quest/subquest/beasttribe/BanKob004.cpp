#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Kobold and the Beautiful
class BanKob004 : public ScriptAPI::QuestRoute
{
public:
  BanKob004() : QuestRoute( 66859 )
  {
    step( 0, Trigger::Talk, 1005931, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006325, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1005931, { dialogue( 4, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 3, Trigger::Range, 4627295 ).ambush( 1, { 4676674, 4676675, 4676676 } );
    step( 4, Trigger::Talk, 1007941, { dialogue( 19, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).interact( 35 );
    step( 5, Trigger::Talk, 2003722 ).interact( 1 ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 6, Trigger::Talk, 1008947, { prompt( 27 ), dialogue( 28 ) } ).give( Counter::BH, 1 );
    step( 7, Trigger::Talk, 1005927, { prompt( 31 ), dialogue( 32 ) } );
    step( SeqFinish, Trigger::Talk, 1005931, { rewards( 34 ) } );
  }
};

EXPOSE_SCRIPT( BanKob004 );
