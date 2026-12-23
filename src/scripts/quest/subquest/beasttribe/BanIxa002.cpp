#include "IxalQuest.h"

using namespace Sapphire;

// Reaching for Cloud Nine
class BanIxa002 : public ScriptAPI::IxalQuest
{
public:
  BanIxa002() : IxalQuest( 67023 )
  {
    step( 0, Trigger::Talk, 1009199, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1009594, { dialogue( 2 ) } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1009218, { prompt( 5 ), dialogue( 6 ) } );
    delivery( 3, 1009595, { prompt( 10 ), dialogue( 11 ) }, 8129, true );
    delivery( 4, 1009199, { prompt( 14 ), dialogue( 15 ) }, 8129 );
    step( SeqFinish, Trigger::Talk, 1009199, { rewards( 18 ) } );
  }
};

EXPOSE_SCRIPT( BanIxa002 );
