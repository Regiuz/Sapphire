#include "IxalQuest.h"

using namespace Sapphire;

// Your Gil's No Good Here
class BanIxa602 : public ScriptAPI::IxalQuest
{
public:
  BanIxa602() : IxalQuest( 67057 )
  {
    step( 0, Trigger::Talk, 1009216, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1009216, { dialogue( 2 ) } ).withoutProgress();
    step( 2, Trigger::Talk, 1009646, { prompt( 3 ), dialogue( 4 ) } ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1009221, { prompt( 6 ), dialogue( 7 ) } );
    delivery( SeqFinish, 1009216, { prompt( 10 ), rewards( 11 ) }, 8121 );
  }
};

EXPOSE_SCRIPT( BanIxa602 );
