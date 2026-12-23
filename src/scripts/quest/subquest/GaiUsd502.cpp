#include "quest/QuestRoute.h"

using namespace Sapphire;

// Alisaie's Path
class GaiUsd502 : public ScriptAPI::QuestRoute
{
public:
  GaiUsd502() : QuestRoute( 65580 )
  {
    step( 0, Trigger::Talk, 1009777, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1009771, { dialogue( 2 ), rewards( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( GaiUsd502 );
