#include "IxalQuest.h"

using namespace Sapphire;

// Getting into Gear
class BanIxa405 : public ScriptAPI::IxalQuest
{
public:
  BanIxa405() : IxalQuest( 67038 )
  {
    step( 0, Trigger::Talk, 1009214, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006406, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1009638, { dialogue( 4 ) } ).count( Counter::AH, 3, 1 ).ambush( 9, { 4893688 } ).collect( Counter::DH ).give( Counter::BH, 3 );
    step( 2, Trigger::Talk, 1009694, { dialogue( 6 ) } ).count( Counter::AH, 3, 2 ).ambush( 10, { 4893689 } ).collect( Counter::DH ).give( Counter::BH, 3 );
    step( 2, Trigger::Talk, 1009695, { dialogue( 8 ) } ).count( Counter::AH, 3, 3 ).ambush( 11, { 4893690 } ).collect( Counter::DH ).give( Counter::BH, 3 );
    step( 2, Trigger::Talk, 1009696, { dialogue( 10 ) } ).count( Counter::AH, 3, 4 ).ambush( 12, { 4893691 } ).collect( Counter::DH ).give( Counter::BH, 3 );
    step( 2, Trigger::Talk, 1009697, { dialogue( 12 ) } ).count( Counter::AH, 3, 5 ).ambush( 13, { 4893692 } ).collect( Counter::DH ).give( Counter::BH, 3 );
    step( 3, Trigger::Talk, 1009218, { prompt( 16 ), dialogue( 17 ) } );
    delivery( SeqFinish, 1009214, { prompt( 20 ), rewards( 21 ) }, 8109 );
  }
};

EXPOSE_SCRIPT( BanIxa405 );
