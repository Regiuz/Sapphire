#include "quest/QuestRoute.h"

using namespace Sapphire;

// What Price Victory
class ChrHdb402 : public ScriptAPI::QuestRoute
{
public:
  ChrHdb402() : QuestRoute( 65738 )
  {
    step( 0, Trigger::Talk, 1010279, { prompt( 0 ), dialogue( 1, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 1, Trigger::Talk, 1010523, { dialogue( 4 ) } );
    step( 2, Trigger::Talk, 1010293, { dialogue( 8, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 3, Trigger::Talk, 1010298, { dialogue( 15, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 4, Trigger::Talk, 1010310, { dialogue( 18, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( SeqFinish, Trigger::Talk, 1010290, { rewards( 21 ) } );
  }
};

EXPOSE_SCRIPT( ChrHdb402 );
