#include "quest/QuestRoute.h"

using namespace Sapphire;

// Lone Survivor
class SubPst021 : public ScriptAPI::QuestRoute
{
public:
  SubPst021() : QuestRoute( 65777 )
  {
    step( 0, Trigger::Talk, 1009153, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1006312, { prompt( 2 ), dialogue( 3 ) } );
    step( 2, Trigger::Talk, 2004858 ).interact( 1 ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1006312, { prompt( 8 ), dialogue( 9, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 4, Trigger::Range, 5072108, { dialogue( 10 ) } ).ambush( 1, { 5072116, 5072118, 5072120 } );
    step( SeqFinish, Trigger::Talk, 1010370, { rewards( 22, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).interact( 35 );
  }
};

EXPOSE_SCRIPT( SubPst021 );
