#include "quest/QuestRoute.h"

using namespace Sapphire;

// All Good Things
class ManFst313 : public ScriptAPI::QuestRoute
{
public:
  ManFst313() : QuestRoute( 66053 )
  {
    step( 0, Trigger::Talk, 1006343, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1003281, { dialogue( 2, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 2, Trigger::Territory, 212, { dialogue( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 2, Trigger::Talk, 1007686, { dialogue( 4 ) } ).withoutProgress();
    step( 2, Trigger::Talk, 1007687, { dialogue( 5 ) } ).withoutProgress();
    step( 3, Trigger::Talk, 1007467, { dialogue( 8, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( SeqFinish, Trigger::Talk, 1006355, { rewards( 9 ), dialogue( 10, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( ManFst313 );
