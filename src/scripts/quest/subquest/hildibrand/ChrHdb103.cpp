#include "quest/QuestRoute.h"

using namespace Sapphire;

// After Her Own Heart
class ChrHdb103 : public ScriptAPI::QuestRoute
{
public:
  ChrHdb103() : QuestRoute( 66742 )
  {
    step( 0, Trigger::Talk, 1001285, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1001691, { dialogue( 2, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 2, Trigger::Talk, 1005713, { dialogue( 4, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 3, Trigger::Talk, 1005716, { dialogue( 10, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 4, Trigger::Talk, 1005717, { dialogue( 16 ) } ).give( Counter::BH, 1 );
    step( 5, Trigger::Talk, 2003001, { dialogue( 21, NONE ) } ).withoutProgress();
    step( 5, Trigger::UseItem, 2003001, { dialogue( 22 ) } ).interact( 1 );
    step( SeqFinish, Trigger::Talk, 1005716, { rewards( 27, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( ChrHdb103 );
