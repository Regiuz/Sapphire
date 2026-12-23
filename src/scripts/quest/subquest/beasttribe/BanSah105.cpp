#include "quest/QuestRoute.h"

using namespace Sapphire;

// Spawning Ground Salvation
class BanSah105 : public ScriptAPI::QuestRoute
{
public:
  BanSah105() : QuestRoute( 66919 )
  {
    step( 0, Trigger::Talk, 1005938, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1008816, { dialogue( 2 ) } ).count( Counter::AH, 3, 1 ).ambush( 9, { 4629559 } ).collect( Counter::EH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 1008817, { dialogue( 4 ) } ).count( Counter::AH, 3, 2 ).ambush( 10, { 4629560 } ).collect( Counter::EH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 1008818, { dialogue( 6 ) } ).count( Counter::AH, 3, 3 ).ambush( 11, { 4629561 } ).collect( Counter::EH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 1008819, { dialogue( 8 ) } ).count( Counter::AH, 3, 4 ).ambush( 12, { 4629562 } ).collect( Counter::EH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 1008820, { dialogue( 10 ) } ).count( Counter::AH, 3, 5 ).ambush( 13, { 4629563 } ).collect( Counter::EH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 1008821, { dialogue( 12 ) } ).count( Counter::AH, 3, 6 ).ambush( 14, { 4629564 } ).collect( Counter::EH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 1008822, { dialogue( 14 ) } ).count( Counter::AH, 3, 7 ).ambush( 15, { 4629565 } ).collect( Counter::EH ).give( Counter::BH, 3 );
    step( 2, Trigger::Talk, 1008823, { dialogue( 20, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 1008823 ).count( Counter::AL, 3, 1 ).spend( Counter::BH );
    step( 2, Trigger::Talk, 1008824, { dialogue( 22, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 1008824 ).count( Counter::AL, 3, 2 ).spend( Counter::BH );
    step( 2, Trigger::Talk, 1008825, { dialogue( 24, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 1008825 ).count( Counter::AL, 3, 3 ).spend( Counter::BH );
    step( SeqFinish, Trigger::Talk, 1005938, { rewards( 27 ) } );
  }
};

EXPOSE_SCRIPT( BanSah105 );
