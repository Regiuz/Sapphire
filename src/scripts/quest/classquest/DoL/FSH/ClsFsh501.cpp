#include "quest/QuestRoute.h"

using namespace Sapphire;

// So Long, and Thanks for All the Fish
class ClsFsh501 : public ScriptAPI::QuestRoute
{
public:
  ClsFsh501() : QuestRoute( 66654 )
  {
    step( 0, Trigger::Talk, 1000857, { prompt( 0 ), dialogue( 1, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 1, Trigger::Talk, 1003629, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1003516, { dialogue( 3 ) } );
    step( 3, Trigger::Talk, 1000856, { dialogue( 5 ) } );
    step( 4, Trigger::Talk, 1000857, { prompt( 7 ), dialogue( 8 ), dialogue( 9, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 4917, 1 } } );
    step( SeqFinish, Trigger::Talk, 1000857, { rewards( 11 ) } );
  }
};

EXPOSE_SCRIPT( ClsFsh501 );
