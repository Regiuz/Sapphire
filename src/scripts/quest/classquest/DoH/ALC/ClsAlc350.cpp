#include "quest/QuestRoute.h"

using namespace Sapphire;

// Cease and Assist
class ClsAlc350 : public ScriptAPI::QuestRoute
{
public:
  ClsAlc350() : QuestRoute( 66183 )
  {
    step( 0, Trigger::Talk, 1002299, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1002281, { dialogue( 1 ) } );
    step( 2, Trigger::Talk, 1002299, { dialogue( 2 ) } );
    step( SeqFinish, Trigger::Talk, 1002299, { prompt( 3 ), rewards( 4, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 4556, 1, true } } );
  }
};

EXPOSE_SCRIPT( ClsAlc350 );
