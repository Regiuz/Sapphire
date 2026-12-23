#include "IxalQuest.h"

using namespace Sapphire;

// The Right Tool for the Tools
class BanIxa205 : public ScriptAPI::IxalQuest
{
public:
  BanIxa205() : IxalQuest( 67044 )
  {
    step( 0, Trigger::Talk, 1009212, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006258, { dialogue( 2 ) } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1009218, { prompt( 4 ), dialogue( 5 ) } );
    delivery( SeqFinish, 1009212, { prompt( 8 ), rewards( 9 ) }, 8099 );
  }
};

EXPOSE_SCRIPT( BanIxa205 );
