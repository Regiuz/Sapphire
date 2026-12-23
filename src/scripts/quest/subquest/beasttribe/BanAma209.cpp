#include "quest/QuestRoute.h"

using namespace Sapphire;

// Hard to Port
class BanAma209 : public ScriptAPI::QuestRoute
{
public:
  BanAma209() : QuestRoute( 66776 )
  {
    step( 0, Trigger::Talk, 1005551, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1005745, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 2003048 ).count( Counter::AL, 3, 1 ).interact( 16 ).collect( Counter::BL ).give( Counter::BH, 3 ).give( Counter::BL, 1 );
    step( 2, Trigger::Talk, 2003049 ).count( Counter::AL, 3, 2 ).interact( 16 ).collect( Counter::BL ).give( Counter::BH, 3 ).give( Counter::BL, 1 );
    step( 2, Trigger::Talk, 2003050 ).count( Counter::AL, 3, 3 ).interact( 16 ).collect( Counter::BL ).give( Counter::BH, 3 ).give( Counter::BL, 1 );
    step( 2, Trigger::Talk, 2003051 ).count( Counter::AL, 3, 4 ).interact( 16 ).collect( Counter::BL ).give( Counter::BH, 3 ).give( Counter::BL, 1 );
    step( 2, Trigger::Talk, 2003052 ).count( Counter::AL, 3, 5 ).interact( 16 ).collect( Counter::BL ).give( Counter::BH, 3 ).give( Counter::BL, 1 );
    step( 2, Trigger::Talk, 2003053 ).count( Counter::AL, 3, 6 ).interact( 16 ).collect( Counter::BL ).give( Counter::BH, 3 ).give( Counter::BL, 1 );
    step( 2, Trigger::Talk, 2003054 ).count( Counter::AL, 3, 7 ).interact( 16 ).collect( Counter::BL ).give( Counter::BH, 3 ).give( Counter::BL, 1 );
    step( 2, Trigger::Talk, 2003055 ).count( Counter::AL, 3, 8 ).interact( 16 ).collect( Counter::BL ).give( Counter::BH, 3 ).give( Counter::BL, 1 );
    step( 2, Trigger::Talk, 2003056 ).interact( 17 ).count( Counter::AH, 1 ).ambush( 1, { 4517450 } ).guardedBy( 4517451 ).give( Counter::BH, 3 ).give( Counter::BL, 1 );
    step( 3, Trigger::Talk, 1005745, { prompt( 37 ), dialogue( 38 ) } );
    step( SeqFinish, Trigger::Talk, 1005551, { rewards( 46 ) } );
  }
};

EXPOSE_SCRIPT( BanAma209 );
