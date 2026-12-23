#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Burst of Inspiration
class ChrHdb302 : public ScriptAPI::QuestRoute
{
public:
  ChrHdb302() : QuestRoute( 66975 )
  {
    step( 0, Trigger::Talk, 1009326, { prompt( 0 ), dialogue( 1, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 1, Trigger::Talk, 1009328, { dialogue( 7, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 2, Trigger::Talk, 1009319, { dialogue( 13, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 3, Trigger::Talk, 1001023, { dialogue( 18 ) } );
    step( SeqFinish, Trigger::Talk, 1009331, { rewards( 24 ) } );
  }
};

EXPOSE_SCRIPT( ChrHdb302 );
