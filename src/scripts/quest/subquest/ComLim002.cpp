#include "quest/QuestRoute.h"

using namespace Sapphire;

// Like Civilized Men and Women (Maelstrom)
class ComLim002 : public ScriptAPI::QuestRoute
{
public:
  ComLim002() : QuestRoute( 67064 )
  {
    step( 0, Trigger::Talk, 1003550, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1009236, { dialogue( 2 ), dialogue( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ), rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( ComLim002 );
