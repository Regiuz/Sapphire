#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Fish out of Water
class ClsFsh351 : public ScriptAPI::QuestRoute
{
public:
  ClsFsh351() : QuestRoute( 66651 )
  {
    step( 0, Trigger::Talk, 1000857, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1004962, { dialogue( 2 ) } );
    step( SeqFinish, Trigger::Talk, 1003628, { prompt( 3 ), rewards( 4, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 5033, 1 } } );
  }
};

EXPOSE_SCRIPT( ClsFsh351 );
