#include "quest/QuestRoute.h"

using namespace Sapphire;

// Drop Dead Shiva
class GaiUsd020 : public ScriptAPI::QuestRoute
{
public:
  GaiUsd020() : QuestRoute( 65626 )
  {
    step( 0, Trigger::Talk, 1007478, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006444, { dialogue( 2, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 2, Trigger::Talk, 1010054, { dialogue( 4 ) } );
    awaitDuty( 3 );
    step( 4, Trigger::Talk, 1006444, { dialogue( 10 ) } );
    step( SeqFinish, Trigger::Talk, 1007478, { rewards( 13 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsd020 );
