#include "quest/QuestRoute.h"

using namespace Sapphire;

// Bird in Hand
class SubCts821 : public ScriptAPI::QuestRoute
{
public:
  SubCts821() : QuestRoute( 67096 )
  {
    step( 0, Trigger::Talk, 1000471, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2004432 ).interact( 2 ).count( Counter::AH, 5, 1 ).collect( Counter::DH ).give( Counter::BH, 5 );
    step( 1, Trigger::Talk, 2004433 ).interact( 2 ).count( Counter::AH, 5, 2 ).collect( Counter::DH ).give( Counter::BH, 5 );
    step( 1, Trigger::Talk, 2004434 ).interact( 2 ).count( Counter::AH, 5, 3 ).collect( Counter::DH ).give( Counter::BH, 5 );
    step( 1, Trigger::Talk, 2004435 ).interact( 2 ).count( Counter::AH, 5, 4 ).collect( Counter::DH ).give( Counter::BH, 5 );
    step( 1, Trigger::Talk, 2004436 ).interact( 2 ).count( Counter::AH, 5, 5 ).collect( Counter::DH ).give( Counter::BH, 5 );
    step( 2, Trigger::Talk, 1000471, { prompt( 14 ), dialogue( 15 ) } );
    step( 3, Trigger::Talk, 1000473, { dialogue( 17 ) } ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 1000471, { prompt( 20 ), dialogue( 21 ) } ).give( Counter::BH, 1 );
    step( 5, Trigger::Talk, 1000470, { dialogue( 24 ) } ).give( Counter::BH, 1 );
    step( 6, Trigger::Talk, 1009569, { dialogue( 27 ) } );
    step( 7, Trigger::Talk, 1000470, { dialogue( 30 ) } );
    step( SeqFinish, Trigger::Talk, 1000471, { rewards( 33 ) } );
  }
};

EXPOSE_SCRIPT( SubCts821 );
