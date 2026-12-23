#include "quest/QuestRoute.h"

using namespace Sapphire;

// Revenge of the Furred
class BanKob005 : public ScriptAPI::QuestRoute
{
public:
  BanKob005() : QuestRoute( 66860 )
  {
    step( 0, Trigger::Talk, 1005927, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1007949, { dialogue( 2, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 2, Trigger::Talk, 1005927, { dialogue( 4, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 3, Trigger::Talk, 1005932, { dialogue( 6 ) } ).give( Counter::BH, 6 );
    step( 4, Trigger::Talk, 2003723, { dialogue( 9, NONE ) } ).withoutProgress();
    step( 4, Trigger::UseItem, 2003723 ).count( Counter::AL, 3, 1 ).give( Counter::BH, 3 ).spend( Counter::BH );
    step( 4, Trigger::Talk, 2003724, { dialogue( 11, NONE ) } ).withoutProgress();
    step( 4, Trigger::UseItem, 2003724 ).count( Counter::AL, 3, 2 ).give( Counter::BH, 3 ).spend( Counter::BH );
    step( 4, Trigger::Talk, 2003725, { dialogue( 13, NONE ) } ).withoutProgress();
    step( 4, Trigger::UseItem, 2003725 ).count( Counter::AL, 3, 3 ).give( Counter::BH, 3 ).spend( Counter::BH );
    step( 5, Trigger::Talk, 1007942, { dialogue( 15 ) } ).give( Counter::BH, 3 );
    step( 6, Trigger::Talk, 2003726, { dialogue( 23, NONE ) } ).withoutProgress();
    step( 6, Trigger::UseItem, 2003726 ).count( Counter::AL, 3, 1 ).spend( Counter::BH );
    step( 6, Trigger::Talk, 2003727, { dialogue( 25, NONE ) } ).withoutProgress();
    step( 6, Trigger::UseItem, 2003727 ).count( Counter::AL, 3, 2 ).spend( Counter::BH );
    step( 6, Trigger::Talk, 2003728, { dialogue( 27, NONE ) } ).withoutProgress();
    step( 6, Trigger::UseItem, 2003728 ).count( Counter::AL, 3, 3 ).spend( Counter::BH );
    step( 7, Trigger::Talk, 1007943, { dialogue( 29 ) } );
    step( 8, Trigger::Talk, 1007944, { dialogue( 41 ) } );
    step( 9, Trigger::Talk, 1007946, { dialogue( 49 ) } );
    step( 10, Trigger::Talk, 1007947, { dialogue( 58 ), dialogue( 59, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 11, Trigger::Talk, 1005927, { dialogue( 68, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( SeqFinish, Trigger::Talk, 1003550, { rewards( 70 ) } );
  }
};

EXPOSE_SCRIPT( BanKob005 );
