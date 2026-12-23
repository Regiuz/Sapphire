#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Pup No Longer (Maelstrom)
class ComLim001 : public ScriptAPI::QuestRoute
{
public:
  ComLim001() : QuestRoute( 66640 )
  {
    step( 0, Trigger::Talk, 1003281, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1005184, { dialogue( 2, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ), dialogue( 3 ), rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( ComLim001 );
