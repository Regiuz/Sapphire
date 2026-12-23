#include "IxalQuest.h"

using namespace Sapphire;

// One Ixal's Buzzard
class BanIxa204 : public ScriptAPI::IxalQuest
{
public:
  BanIxa204() : IxalQuest( 67043 )
  {
    step( 0, Trigger::Talk, 1009212, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Say, 1009634, { dialogue( 2 ) } ).when( 517 ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1009218, { prompt( 5 ), dialogue( 6 ) } );
    delivery( SeqFinish, 1009212, { prompt( 9 ), rewards( 10 ) }, 8098 );
  }
};

EXPOSE_SCRIPT( BanIxa204 );
