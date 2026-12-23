#include "quest/QuestRoute.h"

using namespace Sapphire;

// Eight-armed and Dangerous
class ChrHdb401 : public ScriptAPI::QuestRoute
{
public:
  ChrHdb401() : QuestRoute( 65702 )
  {
    step( 0, Trigger::Talk, 1009357, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1010160, { dialogue( 2, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 2, Trigger::Talk, 1001857, { dialogue( 4 ), dialogue( 5, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 3, Trigger::Talk, 1010160, { dialogue( 8 ) } );
    step( 4, Trigger::Talk, 1010188, { dialogue( 13, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 5, Trigger::Talk, 1010281, { dialogue( 18, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( SeqFinish, Trigger::Talk, 1010287, { rewards( 23, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( ChrHdb401 );
