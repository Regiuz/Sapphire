#include "quest/QuestRoute.h"

using namespace Sapphire;

// Plunder Fire
class BanSah309 : public ScriptAPI::QuestRoute
{
public:
  BanSah309() : QuestRoute( 66944 )
  {
    step( 0, Trigger::Talk, 1005940, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::CL, 4 );
    step( 1, Trigger::Talk, 2004016, { dialogue( 2, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2004016 ).count( Counter::AH, 4, 1 ).spend( Counter::CL ).ambush( 9, { 4665715 } );
    step( 1, Trigger::Talk, 2004017, { dialogue( 6, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2004017 ).count( Counter::AH, 4, 2 ).spend( Counter::CL ).ambush( 10, { 4665716 } );
    step( 1, Trigger::Talk, 2004018, { dialogue( 10, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2004018 ).count( Counter::AH, 4, 3 ).spend( Counter::CL ).ambush( 11, { 4665717 } );
    step( 1, Trigger::Talk, 2004019, { dialogue( 14, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2004019 ).count( Counter::AH, 4, 4 ).spend( Counter::CL ).ambush( 12, { 4665718 } );
    step( 1, Trigger::Talk, 1005946, { dialogue( 18 ), dialogue( 19, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).travel( 138, 4629127, true );
    step( SeqFinish, Trigger::Talk, 1005940, { rewards( 21 ) } );
  }
};

EXPOSE_SCRIPT( BanSah309 );
