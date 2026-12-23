#include "quest/QuestRoute.h"

using namespace Sapphire;

// Know Your Place
class BanKob106 : public ScriptAPI::QuestRoute
{
public:
  BanKob106() : QuestRoute( 66866 )
  {
    step( 0, Trigger::Talk, 1005928, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 3 ).give( Counter::BL, 1 );
    step( 1, Trigger::Talk, 1005932, { dialogue( 2 ) } ).give( Counter::CH, 3 ).give( Counter::CL, 1 );
    step( 2, Trigger::Talk, 2003784, { dialogue( 4, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003784 ).count( Counter::AH, 3, 1 ).give( Counter::BH, 1 ).spend( Counter::CH ).ambush( 9, { 4631095 } );
    step( 2, Trigger::Talk, 2003785, { dialogue( 8, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003785 ).count( Counter::AH, 3, 2 ).give( Counter::BH, 1 ).spend( Counter::CH ).ambush( 10, { 4631100 } );
    step( 2, Trigger::Talk, 2003786, { dialogue( 12, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003786 ).count( Counter::AH, 3, 3 ).give( Counter::BH, 1 ).spend( Counter::CH ).ambush( 11, { 4631135 } );
    step( 3, Trigger::Talk, 2003793, { dialogue( 18, NONE ) } ).withoutProgress();
    step( 3, Trigger::UseItem, 2003793 ).count( Counter::AL, 1, 1 ).spend( Counter::BH );
    step( 4, Trigger::Talk, 2003794 ).interact( 1 ).count( Counter::AH, 1, 1 ).ambush( 9, { 4631329 } ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 2003795 ).interact( 1 ).count( Counter::AH, 1, 2 ).ambush( 10, { 4631330 } ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 2003796 ).interact( 1 ).count( Counter::AH, 1, 3 ).ambush( 11, { 4631331 } ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 2003797 ).interact( 1 ).count( Counter::AH, 1, 4 ).ambush( 12, { 4631332 } ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 2003798 ).interact( 1 ).count( Counter::AH, 1, 5 ).ambush( 13, { 4631333 } ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 2003799 ).interact( 1 ).count( Counter::AH, 1, 6 ).ambush( 14, { 4631334 } ).give( Counter::BH, 1 );
    step( 5, Trigger::Talk, 1005932, { prompt( 62 ), dialogue( 63 ) } );
    step( SeqFinish, Trigger::Talk, 1005928, { rewards( 71 ) } );
  }
};

EXPOSE_SCRIPT( BanKob106 );
