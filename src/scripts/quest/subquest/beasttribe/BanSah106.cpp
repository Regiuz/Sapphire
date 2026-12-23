#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Quick Snip
class BanSah106 : public ScriptAPI::QuestRoute
{
public:
  BanSah106() : QuestRoute( 66920 )
  {
    step( 0, Trigger::Talk, 1005938, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 383 ).when( 2533 ).count( Counter::BH, 2 ).give( Counter::DH, 2 );
    step( 2, Trigger::Talk, 2003840, { dialogue( 5, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003840 ).count( Counter::AH, 2, 1 ).collect( Counter::DL ).give( Counter::BH, 2 ).spend( Counter::DH ).ambush( 9, { 4631982 } );
    step( 2, Trigger::Talk, 2003841, { dialogue( 9, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003841 ).count( Counter::AH, 2, 2 ).collect( Counter::DL ).give( Counter::BH, 2 ).spend( Counter::DH ).ambush( 10, { 4631984 } );
    step( 2, Trigger::Talk, 2003842, { dialogue( 13, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003842 ).count( Counter::AH, 2, 3 ).collect( Counter::DL ).give( Counter::BH, 2 ).spend( Counter::DH ).ambush( 11, { 4631986 } );
    step( 2, Trigger::Talk, 2003843, { dialogue( 17, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003843 ).count( Counter::AH, 2, 4 ).collect( Counter::DL ).give( Counter::BH, 2 ).spend( Counter::DH ).ambush( 12, { 4631987 } );
    step( 2, Trigger::Talk, 2003844, { dialogue( 21, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003844 ).count( Counter::AH, 2, 5 ).collect( Counter::DL ).give( Counter::BH, 2 ).spend( Counter::DH ).ambush( 13, { 4631990 } );
    step( 1, Trigger::Talk, 1005946, { dialogue( 2 ), dialogue( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).travel( 138, 4629125, true );
    step( 2, Trigger::Talk, 1005946, { dialogue( 2 ), dialogue( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).travel( 138, 4629125, true );
    step( SeqFinish, Trigger::Talk, 1005938, { prompt( 28 ), rewards( 29 ) } );
  }
};

EXPOSE_SCRIPT( BanSah106 );
