#include "IxalQuest.h"

using namespace Sapphire;

// Tanks for Nothing
class BanIxa505 : public ScriptAPI::IxalQuest
{
public:
  BanIxa505() : IxalQuest( 67049 )
  {
    step( 0, Trigger::Talk, 1009215, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1009220, { dialogue( 2 ) } ).give( Counter::CH, 1 );
    step( 2, Trigger::Talk, 2004479 ).interact( 1 ).count( Counter::AH, 1 ).ambush( 1, { 4890652 } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 2, Trigger::Talk, 2004480 ).interact( 1 ).count( Counter::AH, 1 ).ambush( 2, { 4890653 } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 2, Trigger::Talk, 2004481 ).interact( 1 ).count( Counter::AH, 1 ).ambush( 3, { 4890654 } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 3, Trigger::Talk, 1009220, { prompt( 24 ), dialogue( 25 ) } );
    delivery( SeqFinish, 1009215, { prompt( 33 ), rewards( 34 ) }, 8117 );
  }
};

EXPOSE_SCRIPT( BanIxa505 );
