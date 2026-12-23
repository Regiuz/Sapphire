#include "quest/QuestRoute.h"

using namespace Sapphire;

// Thanks For Your Support
class SubPst012 : public ScriptAPI::QuestRoute
{
public:
  SubPst012() : QuestRoute( 67108 )
  {
    step( 0, Trigger::Talk, 1009153, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1000856, { prompt( 2 ), dialogue( 3 ) } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1009733, { prompt( 5 ), dialogue( 6 ) } );
    step( 3, Trigger::Talk, 2004568 ).interact( 1 ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 2004570, { dialogue( 13, NONE ) } ).withoutProgress();
    step( 4, Trigger::UseItem, 2004570, { dialogue( 14, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).interact( 1 );
    step( SeqFinish, Trigger::Talk, 1009735, { prompt( 18 ), rewards( 19, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 4870, 1 } } );
  }
};

EXPOSE_SCRIPT( SubPst012 );
