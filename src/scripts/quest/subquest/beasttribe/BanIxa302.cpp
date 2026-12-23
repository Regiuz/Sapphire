#include "IxalQuest.h"

using namespace Sapphire;

// An Empty Sack Cannot Hang Downright
class BanIxa302 : public ScriptAPI::IxalQuest
{
public:
  BanIxa302() : IxalQuest( 67051 )
  {
    step( 0, Trigger::Talk, 1009213, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Say, 1009639, { dialogue( 2 ), dialogue( 3 ) } ).count( Counter::BH, 1 ).collect( Counter::BL ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 1, Trigger::Talk, 1000776, { dialogue( 5 ) } ).count( Counter::AL, 1 ).collect( Counter::CH ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 2, Trigger::Talk, 1009219, { prompt( 8 ), dialogue( 9 ) } );
    delivery( SeqFinish, 1009213, { prompt( 13 ), rewards( 14 ) }, 8101 );
  }
};

EXPOSE_SCRIPT( BanIxa302 );
