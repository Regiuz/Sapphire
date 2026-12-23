#include "quest/QuestRoute.h"

using namespace Sapphire;

// Momentary Miracle
class ClsAlc500 : public ScriptAPI::QuestRoute
{
public:
  ClsAlc500() : QuestRoute( 66186 )
  {
    step( 0, Trigger::Talk, 1002299, { prompt( 0 ), dialogue( 90, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 1, Trigger::Talk, 1003927, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1001301, { dialogue( 3 ) } ).count( Counter::AH, 3, 1 );
    step( 2, Trigger::Talk, 1001309, { dialogue( 4 ) } ).count( Counter::AH, 3, 2 );
    step( 2, Trigger::Talk, 1001354, { dialogue( 5 ) } ).count( Counter::AH, 3, 3 );
    step( 2, Trigger::Talk, 1003927, { dialogue( 6 ) } ).withoutProgress();
    step( 3, Trigger::Talk, 1002299, { prompt( 7 ), dialogue( 8 ), dialogue( 9, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 1987, 1, true, false, 5721 } } );
    step( SeqFinish, Trigger::Talk, 1002299, { rewards( 10 ) } );
  }
};

EXPOSE_SCRIPT( ClsAlc500 );
