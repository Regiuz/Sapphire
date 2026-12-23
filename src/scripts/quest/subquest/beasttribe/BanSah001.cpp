#include "quest/QuestRoute.h"

using namespace Sapphire;

// They Came from the Deep
class BanSah001 : public ScriptAPI::QuestRoute
{
public:
  BanSah001() : QuestRoute( 66910 )
  {
    step( 0, Trigger::Talk, 1003281, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1008826, { dialogue( 2, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).give( Counter::BL, 2 );
    step( 2, Trigger::Talk, 1008829, { dialogue( 20, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 1008829, { dialogue( 21 ) } ).count( Counter::AL, 2, 1 ).spend( Counter::BL );
    step( 2, Trigger::Talk, 1008830, { dialogue( 23, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 1008830, { dialogue( 24 ) } ).count( Counter::AL, 2, 2 ).spend( Counter::BL );
    step( 2, Trigger::Talk, 1008831, { dialogue( 27 ) } ).count( Counter::BH, 2, 3 ).interact( 34 );
    step( 2, Trigger::Talk, 1008832, { dialogue( 30 ) } ).count( Counter::BH, 2, 4 ).interact( 34 );
    step( 3, Trigger::Talk, 1008826, { dialogue( 45, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 1008827, { dialogue( 62 ) } ).give( Counter::BH, 1 );
    step( 5, Trigger::Talk, 1008916, { prompt( 73 ), dialogue( 74 ) } );
    step( SeqFinish, Trigger::Talk, 1005937, { rewards( 86, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( BanSah001 );
