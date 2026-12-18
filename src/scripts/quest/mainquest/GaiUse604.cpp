#include "quest/QuestRoute.h"

using namespace Sapphire;

// Committed to the Cause
class GaiUse604 : public ScriptAPI::QuestRoute
{
public:
  GaiUse604() : QuestRoute( 65909 )
  {
    step( 0, Trigger::Talk, 1010953, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1010896, { dialogue( 2, HIDE_HOTBAR | CONDITION_CUTSCENE ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse604 );
