#include "quest/QuestRoute.h"

using namespace Sapphire;

// Her Last Vow
class ChrHdb505 : public ScriptAPI::QuestRoute
{
public:
  ChrHdb505() : QuestRoute( 66038 )
  {
    step( 0, Trigger::Talk, 1011707, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1011714, { dialogue( 3 ) } );
    step( 2, Trigger::Talk, 2005188, { dialogue( 18 ) } ).withoutProgress();
    step( 2, Trigger::Say, 2005188, { dialogue( 19, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 3, Trigger::Talk, 1011722, { dialogue( 33 ) } );
    awaitDuty( 4 );
    step( 5, Trigger::Territory, 153, { dialogue( 45, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( SeqFinish, Trigger::Talk, 1011723, { dialogue( 47 ), rewards( 48, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( ChrHdb505 );
