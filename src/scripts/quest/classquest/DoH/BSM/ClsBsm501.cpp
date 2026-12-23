#include "quest/QuestRoute.h"

using namespace Sapphire;

// Waiting in the Winglet
class ClsBsm501 : public ScriptAPI::QuestRoute
{
public:
  ClsBsm501() : QuestRoute( 65838 )
  {
    step( 0, Trigger::Talk, 1000997, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1001005, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1005177, { dialogue( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 3, Trigger::Talk, 1001005, { prompt( 4 ), dialogue( 5 ), dialogue( 6, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 1663, 1, true, false, 5676 } } );
    step( 4, Trigger::Talk, 1005178, { dialogue( 7 ) } );
    step( SeqFinish, Trigger::Talk, 1000997, { rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( ClsBsm501 );
