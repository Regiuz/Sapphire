#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Business of Betrothal
class ChrHdb301 : public ScriptAPI::QuestRoute
{
public:
  ChrHdb301() : QuestRoute( 66974 )
  {
    step( 0, Trigger::Talk, 1008757, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1009305, { dialogue( 2, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 2, Trigger::Talk, 1009307, { dialogue( 5 ) } );
    step( 3, Trigger::Talk, 1009310, { dialogue( 10, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 4, Trigger::Talk, 1009308, { dialogue( 16 ) } );
    step( 5, Trigger::Talk, 1009311, { dialogue( 20, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 6, Trigger::Talk, 1009317, { dialogue( 25, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( SeqFinish, Trigger::Talk, 2004317, { rewards( 31, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( ChrHdb301 );
