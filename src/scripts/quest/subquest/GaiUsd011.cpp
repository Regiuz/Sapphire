#include "quest/QuestRoute.h"

using namespace Sapphire;

// Primal Nature
class GaiUsd011 : public ScriptAPI::QuestRoute
{
public:
  GaiUsd011() : QuestRoute( 66730 )
  {
    step( 0, Trigger::Talk, 1007478, { prompt( 0 ), dialogue( 1, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( SeqFinish, Trigger::Talk, 1000168, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsd011 );
