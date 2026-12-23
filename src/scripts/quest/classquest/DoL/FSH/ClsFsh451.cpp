#include "quest/QuestRoute.h"

using namespace Sapphire;

// I Believe Fish Can Fly
class ClsFsh451 : public ScriptAPI::QuestRoute
{
public:
  ClsFsh451() : QuestRoute( 66653 )
  {
    step( 0, Trigger::Talk, 1000857, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1003629, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1006804, { dialogue( 3 ) } );
    step( SeqFinish, Trigger::Talk, 1000857, { prompt( 5 ), rewards( 6, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 5040, 5 } } );
  }
};

EXPOSE_SCRIPT( ClsFsh451 );
