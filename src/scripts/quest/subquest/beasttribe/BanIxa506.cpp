#include "IxalQuest.h"

using namespace Sapphire;

// Never Steer You Wrong
class BanIxa506 : public ScriptAPI::IxalQuest
{
public:
  BanIxa506() : IxalQuest( 67055 )
  {
    step( 0, Trigger::Talk, 1009215, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1009220, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1009640, { dialogue( 4 ) } ).count( Counter::AH, 3, 1 ).ambush( 9, { 4890681 } ).collect( Counter::DH ).give( Counter::BH, 3 );
    step( 2, Trigger::Talk, 1009669, { dialogue( 6 ) } ).count( Counter::AH, 3, 2 ).ambush( 10, { 4890682 } ).collect( Counter::DH ).give( Counter::BH, 3 );
    step( 2, Trigger::Talk, 1009670, { dialogue( 8 ) } ).count( Counter::AH, 3, 3 ).ambush( 11, { 4890683 } ).collect( Counter::DH ).give( Counter::BH, 3 );
    step( 2, Trigger::Talk, 1009671, { dialogue( 10 ) } ).count( Counter::AH, 3, 4 ).ambush( 12, { 4890684 } ).collect( Counter::DH ).give( Counter::BH, 3 );
    step( 2, Trigger::Talk, 1009672, { dialogue( 12 ) } ).count( Counter::AH, 3, 5 ).ambush( 13, { 4890685 } ).collect( Counter::DH ).give( Counter::BH, 3 );
    step( 3, Trigger::Talk, 1009220, { prompt( 16 ), dialogue( 17 ) } );
    delivery( SeqFinish, 1009215, { prompt( 19 ), rewards( 20 ) }, 8118 );
  }
};

EXPOSE_SCRIPT( BanIxa506 );
