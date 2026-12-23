#include "quest/QuestRoute.h"

using namespace Sapphire;

// Best of Three
class ClsArm401 : public ScriptAPI::QuestRoute
{
public:
  ClsArm401() : QuestRoute( 65818 )
  {
    step( 0, Trigger::Talk, 1001000, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1001001, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1001000, { prompt( 3 ), dialogue( 4, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 3149, 1, true } }, true );
    step( SeqFinish, Trigger::Talk, 1001001, { prompt( 5 ), rewards( 6 ) } ).deliver( { { 3149, 1, true } } );
  }
};

EXPOSE_SCRIPT( ClsArm401 );
