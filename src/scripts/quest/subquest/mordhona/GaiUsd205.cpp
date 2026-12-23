#include "quest/QuestRoute.h"

using namespace Sapphire;

// For Prosperity
class GaiUsd205 : public ScriptAPI::QuestRoute
{
public:
  GaiUsd205() : QuestRoute( 66739 )
  {
    step( 0, Trigger::Talk, 1007763, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1006725, { dialogue( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ), rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsd205 );
