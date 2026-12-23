#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Taste of Home
class ClsCul451 : public ScriptAPI::QuestRoute
{
public:
  ClsCul451() : QuestRoute( 65805 )
  {
    step( 0, Trigger::Talk, 1000947, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1001537, { dialogue( 2 ) } );
    step( SeqFinish, Trigger::Talk, 1001537, { prompt( 3 ), rewards( 4, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 4679, 1, true } } );
  }
};

EXPOSE_SCRIPT( ClsCul451 );
