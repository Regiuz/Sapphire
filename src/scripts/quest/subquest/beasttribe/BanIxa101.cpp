#include "IxalQuest.h"

using namespace Sapphire;

// Trust, but Verify
class BanIxa101 : public ScriptAPI::IxalQuest
{
public:
  BanIxa101() : IxalQuest( 67030 )
  {
    step( 0, Trigger::Talk, 1009211, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1000656, { dialogue( 2 ) } ).give( Counter::CL, 1 ).give( Counter::DH, 1 );
    step( 2, Trigger::UseItem, 2004452, { dialogue( 4 ) } ).count( Counter::AH, 1 ).ambush( 1, { 4890723 } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 2, Trigger::UseItem, 2004453, { dialogue( 11 ) } ).count( Counter::AH, 1 ).ambush( 2, { 4890724 } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 2, Trigger::UseItem, 2004454, { dialogue( 16 ) } ).count( Counter::AH, 1 ).ambush( 3, { 4890725 } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 2, Trigger::UseItem, 2004455, { dialogue( 21 ) } ).count( Counter::AH, 1 ).ambush( 4, { 4890726 } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 3, Trigger::Talk, 1000656, { prompt( 26 ), dialogue( 27 ) } );
    delivery( SeqFinish, 1009211, { prompt( 29 ), rewards( 30 ) }, 8091 );
  }
};

EXPOSE_SCRIPT( BanIxa101 );
