#include "quest/QuestRoute.h"

using namespace Sapphire;

// He Ain't Heavy
class GaiUsa702 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa702() : QuestRoute( 66311 )
  {
    step( 0, Trigger::Talk, 1000332, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1006219, { dialogue( 1 ) } );
    step( 2, Trigger::Talk, 1000332, { dialogue( 2 ) } );
    step( 3, Trigger::Talk, 1006679, { dialogue( 3 ) } ).ambush( 1, { 4278416 } );
    step( 4, Trigger::Talk, 1006679, { dialogue( 4, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( SeqFinish, Trigger::Talk, 1000332, { rewards( 5 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa702 );
