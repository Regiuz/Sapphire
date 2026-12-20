#include "quest/QuestRoute.h"

using namespace Sapphire;

// Nouveau Riche
class GaiUsa308 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa308() : QuestRoute( 66276 )
  {
    step( 0, Trigger::Talk, 1000590, { prompt( 0 ), dialogue( 90, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 1, Trigger::Talk, 1006199, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1006200, { dialogue( 3 ) } );
    step( 3, Trigger::Talk, 1006201, { dialogue( 12 ) } ).ambush( 1, { 4293402 } );
    step( 4, Trigger::Talk, 1006201, { dialogue( 23 ) } );
    step( 5, Trigger::Talk, 1006202, { dialogue( 26 ) } );
    step( 6, Trigger::Talk, 1006203, { prompt( 29 ) } ).challenge( 13 );
    step( SeqFinish, Trigger::Talk, 1000590, { rewards( 32 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa308 );
