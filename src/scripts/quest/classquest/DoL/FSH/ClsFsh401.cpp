#include "quest/QuestRoute.h"

using namespace Sapphire;

// Fishing in the Rain
class ClsFsh401 : public ScriptAPI::QuestRoute
{
public:
  ClsFsh401() : QuestRoute( 66652 )
  {
    step( 0, Trigger::Talk, 1000857, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1003629, { dialogue( 2 ) } );
    step( SeqFinish, Trigger::Talk, 1003629, { prompt( 3 ), rewards( 4, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 4905, 5 } } );
  }
};

EXPOSE_SCRIPT( ClsFsh401 );
