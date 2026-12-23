#include "quest/QuestRoute.h"

using namespace Sapphire;

// Fodder for the Flamefangs
class BanAma308 : public ScriptAPI::QuestRoute
{
public:
  BanAma308() : QuestRoute( 66785 )
  {
    step( 0, Trigger::Talk, 1005552, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2003087 ).interact( 50 ).count( Counter::AH, 3, 1 ).ambush( 9, { 4520556 } ).collect( Counter::EH ).give( Counter::EH, 3 );
    step( 1, Trigger::Talk, 2003088 ).interact( 50 ).count( Counter::AH, 3, 2 ).ambush( 10, { 4520557 } ).collect( Counter::EH ).give( Counter::EH, 3 );
    step( 1, Trigger::Talk, 2003089 ).interact( 50 ).count( Counter::AH, 3, 3 ).ambush( 11, { 4520558 } ).collect( Counter::EH ).give( Counter::EH, 3 );
    step( 1, Trigger::Talk, 2003090 ).interact( 50 ).count( Counter::AH, 3, 4 ).ambush( 12, { 4520559 } ).collect( Counter::EH ).give( Counter::EH, 3 );
    step( 1, Trigger::Talk, 2003091 ).interact( 50 ).count( Counter::AH, 3, 5 ).ambush( 13, { 4520560 } ).collect( Counter::EH ).give( Counter::EH, 3 );
    step( 1, Trigger::Talk, 2003092 ).interact( 50 ).count( Counter::AH, 3, 6 ).ambush( 14, { 4520561 } ).collect( Counter::EH ).give( Counter::EH, 3 );
    step( 1, Trigger::Talk, 2003093 ).interact( 50 ).count( Counter::AH, 3, 7 ).ambush( 15, { 4520562 } ).collect( Counter::EH ).give( Counter::EH, 3 );
    step( 2, Trigger::Talk, 2003083, { dialogue( 17, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003083 ).count( Counter::AH, 3, 1 ).spend( Counter::EH );
    step( 2, Trigger::Talk, 2003084, { dialogue( 19, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003084 ).count( Counter::AH, 3, 2 ).spend( Counter::EH );
    step( 2, Trigger::Talk, 2003085, { dialogue( 21, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003085 ).count( Counter::AH, 3, 3 ).spend( Counter::EH );
    step( 2, Trigger::Talk, 2003086, { dialogue( 23, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003086 ).count( Counter::AH, 3, 4 ).spend( Counter::EH );
    step( 2, Trigger::Talk, 2003094, { dialogue( 29, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003094 ).count( Counter::AH, 3, 5 ).spend( Counter::EH );
    step( 2, Trigger::Talk, 2003095, { dialogue( 32, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003095 ).count( Counter::AH, 3, 6 ).spend( Counter::EH );
    step( 2, Trigger::Talk, 2003096, { dialogue( 35, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003096 ).count( Counter::AH, 3, 7 ).spend( Counter::EH );
    step( SeqFinish, Trigger::Talk, 1005552, { rewards( 39 ) } );
  }
};

EXPOSE_SCRIPT( BanAma308 );
