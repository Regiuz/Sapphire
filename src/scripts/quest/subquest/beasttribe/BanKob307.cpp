#include "quest/QuestRoute.h"

using namespace Sapphire;

// Spread the Wealth
class BanKob307 : public ScriptAPI::QuestRoute
{
public:
  BanKob307() : QuestRoute( 66906 )
  {
    step( 0, Trigger::Talk, 1005930, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 3 ).give( Counter::BL, 1 );
    step( 1, Trigger::Talk, 1005932, { dialogue( 2 ) } ).give( Counter::CH, 3 ).give( Counter::CL, 1 );
    step( 2, Trigger::Talk, 2003909, { dialogue( 4, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003909 ).count( Counter::AH, 3, 1 ).give( Counter::BH, 1 ).spend( Counter::CH ).ambush( 9, { 4635108 } );
    step( 2, Trigger::Talk, 2003910, { dialogue( 8, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003910 ).count( Counter::AH, 3, 2 ).give( Counter::BH, 1 ).spend( Counter::CH ).ambush( 10, { 4635109 } );
    step( 2, Trigger::Talk, 2003911, { dialogue( 12, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003911 ).count( Counter::AH, 3, 3 ).give( Counter::BH, 1 ).spend( Counter::CH ).ambush( 11, { 4635110 } );
    step( 3, Trigger::Talk, 2003912, { dialogue( 20, NONE ) } ).withoutProgress();
    step( 3, Trigger::UseItem, 2003912 ).count( Counter::AL, 1, 1 ).spend( Counter::BH );
    step( SeqFinish, Trigger::Talk, 1005930, { rewards( 32 ) } );
  }
};

EXPOSE_SCRIPT( BanKob307 );
