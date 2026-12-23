#include "IxalQuest.h"

using namespace Sapphire;

// Right-wing Aeronautics
class BanIxa403 : public ScriptAPI::IxalQuest
{
public:
  BanIxa403() : IxalQuest( 67036 )
  {
    step( 0, Trigger::Talk, 1009214, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2004472 ).interact( 31 ).count( Counter::AH, 3, 1 ).collect( Counter::EH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2004473 ).interact( 31 ).count( Counter::AH, 3, 2 ).collect( Counter::EH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2004474 ).interact( 31 ).count( Counter::AH, 3, 3 ).collect( Counter::EH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2004475 ).interact( 31 ).count( Counter::AH, 3, 4 ).collect( Counter::EH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2004476 ).interact( 31 ).count( Counter::AH, 3, 5 ).collect( Counter::EH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2004477 ).interact( 31 ).count( Counter::AH, 3, 6 ).collect( Counter::EH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2004478 ).interact( 31 ).count( Counter::AH, 3, 7 ).collect( Counter::EH ).give( Counter::BH, 3 );
    step( 2, Trigger::Talk, 1009218, { prompt( 24 ), dialogue( 25 ) } );
    delivery( SeqFinish, 1009214, { prompt( 34 ), rewards( 35 ) }, 8107 );
  }
};

EXPOSE_SCRIPT( BanIxa403 );
