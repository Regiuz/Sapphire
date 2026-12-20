#include "quest/QuestRoute.h"

using namespace Sapphire;

// Into the Eye of the Storm
class GaiUsc102 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc102() : QuestRoute( 66489 )
  {
    step( 0, Trigger::Talk, 1006492, { prompt( 0 ), dialogue( 1, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 0, Trigger::Talk, 1000106, { prompt( 2 ) } ).travel( 132, 4103392, true );
    step( SeqFinish, Trigger::Talk, 1006493, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc102 );
