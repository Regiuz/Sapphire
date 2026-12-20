#include "quest/QuestRoute.h"

using namespace Sapphire;

// Brotherly Love
class GaiUsa201 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa201() : QuestRoute( 66260 )
  {
    step( 0, Trigger::Talk, 1000580, { prompt( 0 ), dialogue( 90, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 1, Trigger::Talk, 1002937, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1000580, { dialogue( 3 ) } );
    step( 3, Trigger::Talk, 1002998, { prompt( 4 ) } ).challenge( 57 );
    step( SeqFinish, Trigger::Talk, 1000580, { rewards( 11, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa201 );
