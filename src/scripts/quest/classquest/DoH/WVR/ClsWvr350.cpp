#include "quest/QuestRoute.h"

using namespace Sapphire;

// Designed by Committee
class ClsWvr350 : public ScriptAPI::QuestRoute
{
public:
  ClsWvr350() : QuestRoute( 66187 )
  {
    step( 0, Trigger::Talk, 1003818, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1003915, { dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1003818, { prompt( 2 ), rewards( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 3125, 1, true } } );
  }
};

EXPOSE_SCRIPT( ClsWvr350 );
