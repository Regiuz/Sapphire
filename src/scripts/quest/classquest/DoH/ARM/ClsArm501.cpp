#include "quest/QuestRoute.h"

using namespace Sapphire;

// Rivalry and Respect
class ClsArm501 : public ScriptAPI::QuestRoute
{
public:
  ClsArm501() : QuestRoute( 65820 )
  {
    step( 0, Trigger::Talk, 1001000, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1001540, { prompt( 2 ), dialogue( 3 ), dialogue( 4, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 3203, 1, true, false, 5666 } } );
    step( 2, Trigger::Talk, 1001001, { dialogue( 5 ) } );
    step( SeqFinish, Trigger::Talk, 1001000, { rewards( 6, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( ClsArm501 );
