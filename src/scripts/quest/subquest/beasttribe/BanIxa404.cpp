#include "IxalQuest.h"

using namespace Sapphire;

// Left-wing Aeronautics
class BanIxa404 : public ScriptAPI::IxalQuest
{
public:
  BanIxa404() : IxalQuest( 67037 )
  {
    step( 0, Trigger::Talk, 1009214, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Say, 1009637, { dialogue( 2 ) } ).when( 401 ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1009218, { prompt( 5 ), dialogue( 6 ) } );
    delivery( SeqFinish, 1009214, { prompt( 9 ), rewards( 10 ) }, 8108 );
  }
};

EXPOSE_SCRIPT( BanIxa404 );
