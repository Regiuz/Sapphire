#include "IxalQuest.h"

using namespace Sapphire;

// In Case of Emergency
class BanIxa606 : public ScriptAPI::IxalQuest
{
public:
  BanIxa606() : IxalQuest( 67103 )
  {
    step( 0, Trigger::Talk, 1009216, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2004490 ).interact( 31 ).count( Counter::AL, 3, 1 ).collect( Counter::BH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2004491 ).interact( 31 ).count( Counter::AL, 3, 2 ).collect( Counter::BH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2004492 ).interact( 31 ).count( Counter::AL, 3, 3 ).collect( Counter::BH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2004493 ).interact( 31 ).count( Counter::AL, 3, 4 ).collect( Counter::BH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2004494 ).interact( 31 ).count( Counter::AL, 3, 5 ).collect( Counter::BH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2004495 ).interact( 31 ).count( Counter::AL, 3, 6 ).collect( Counter::BH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2004496 ).interact( 31 ).count( Counter::AL, 3, 7 ).collect( Counter::BH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2004497 ).interact( 31 ).count( Counter::AL, 3, 8 ).collect( Counter::BH ).give( Counter::BH, 3 );
    step( 2, Trigger::Talk, 1009221, { prompt( 35 ), dialogue( 36 ) } );
    delivery( SeqFinish, 1009216, { prompt( 54 ), rewards( 55 ) }, 8126 );
  }
};

EXPOSE_SCRIPT( BanIxa606 );
