#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Subtle Inquiry
class ClsWvr400 : public ScriptAPI::QuestRoute
{
public:
  ClsWvr400() : QuestRoute( 66188 )
  {
    step( 0, Trigger::Talk, 1003818, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1003918, { dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1003818, { prompt( 2 ), rewards( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 3413, 1, true } } );
  }
};

EXPOSE_SCRIPT( ClsWvr400 );
