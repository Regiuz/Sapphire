#include "quest/QuestRoute.h"

using namespace Sapphire;

// Alisaie's Pledge
class GaiUsd102 : public ScriptAPI::QuestRoute
{
public:
  GaiUsd102() : QuestRoute( 66696 )
  {
    step( 0, Trigger::Talk, 1007478, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1007684, { dialogue( 2 ), rewards( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( GaiUsd102 );
