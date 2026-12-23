#include "quest/QuestRoute.h"

using namespace Sapphire;

// But I Hardly Noah
class GaiUsd701 : public ScriptAPI::QuestRoute
{
public:
  GaiUsd701() : QuestRoute( 66033 )
  {
    step( 0, Trigger::Talk, 1004349, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1011655, { rewards( 2, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( GaiUsd701 );
