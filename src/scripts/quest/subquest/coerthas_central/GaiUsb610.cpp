#include "quest/QuestRoute.h"

using namespace Sapphire;

// Adding Fuel to the Fire
class GaiUsb610 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb610() : QuestRoute( 66428 )
  {
    step( 0, Trigger::Talk, 1006388, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2002113 ).interact( 1 ).count( Counter::AL, 8, 1 ).collect( Counter::BH ).give( Counter::BH, 8 );
    step( 1, Trigger::Talk, 2002114 ).interact( 1 ).count( Counter::AL, 8, 2 ).collect( Counter::BH ).give( Counter::BH, 8 );
    step( 1, Trigger::Talk, 2002115 ).interact( 1 ).count( Counter::AL, 8, 3 ).collect( Counter::BH ).give( Counter::BH, 8 );
    step( 1, Trigger::Talk, 2002116 ).interact( 1 ).count( Counter::AL, 8, 4 ).collect( Counter::BH ).give( Counter::BH, 8 );
    step( 1, Trigger::Talk, 2002117 ).interact( 1 ).count( Counter::AL, 8, 5 ).collect( Counter::BH ).give( Counter::BH, 8 );
    step( 1, Trigger::Talk, 2002118 ).interact( 1 ).count( Counter::AL, 8, 6 ).collect( Counter::BH ).give( Counter::BH, 8 );
    step( 1, Trigger::Talk, 2002119 ).interact( 1 ).count( Counter::AL, 8, 7 ).collect( Counter::BH ).give( Counter::BH, 8 );
    step( 1, Trigger::Talk, 2002120 ).interact( 1 ).count( Counter::AL, 8, 8 ).collect( Counter::BH ).give( Counter::BH, 8 );
    step( SeqFinish, Trigger::Talk, 1006386, { prompt( 18 ), rewards( 19 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb610 );
