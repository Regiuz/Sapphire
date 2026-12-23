#include "quest/QuestRoute.h"

using namespace Sapphire;

// Imperial Intruders
class BanSyl107 : public ScriptAPI::QuestRoute
{
public:
  BanSyl107() : QuestRoute( 66799 )
  {
    step( 0, Trigger::Talk, 1005561, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::EH, 4 );
    step( 1, Trigger::Talk, 1005805, { dialogue( 2, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 1005805 ).count( Counter::AH, 4, 1 ).spend( Counter::EH ).ambush( 9, { 4551504 } );
    step( 1, Trigger::Talk, 1005818, { dialogue( 4, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 1005818 ).count( Counter::AH, 4, 2 ).spend( Counter::EH ).ambush( 10, { 4551507 } );
    step( 1, Trigger::Talk, 1005819, { dialogue( 6, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 1005819 ).count( Counter::AH, 4, 3 ).spend( Counter::EH ).ambush( 11, { 4551510 } );
    step( 1, Trigger::Talk, 1005820, { dialogue( 8, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 1005820 ).count( Counter::AH, 4, 4 ).spend( Counter::EH ).ambush( 12, { 4551514 } );
    step( 1, Trigger::Talk, 1005821, { dialogue( 10, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 1005821 ).count( Counter::AH, 4, 5 ).spend( Counter::EH ).ambush( 13, { 4551540 } );
    step( 1, Trigger::Talk, 1005822, { dialogue( 12, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 1005822 ).count( Counter::AH, 4, 6 ).spend( Counter::EH ).ambush( 14, { 4551545 } );
    step( 1, Trigger::Talk, 1005823, { dialogue( 14, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 1005823 ).count( Counter::AH, 4, 7 ).spend( Counter::EH ).ambush( 15, { 4551549 } );
    step( SeqFinish, Trigger::Talk, 1005561, { rewards( 17 ) } );
  }
};

EXPOSE_SCRIPT( BanSyl107 );
