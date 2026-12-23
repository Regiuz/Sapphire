#include "IxalQuest.h"

using namespace Sapphire;

// A Hard Knock Life
class BanIxa502 : public ScriptAPI::IxalQuest
{
public:
  BanIxa502() : IxalQuest( 67046 )
  {
    step( 0, Trigger::Talk, 1009215, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1009220, { dialogue( 2 ) } ).give( Counter::BL, 1 );
    step( 2, Trigger::Talk, 1009215, { dialogue( 5 ) } ).withoutProgress();
    step( 3, Trigger::Talk, 1009220, { prompt( 6 ), dialogue( 7 ) } );
    delivery( SeqFinish, 1009215, { prompt( 9 ), rewards( 10 ) }, 8113 );
  }
};

EXPOSE_SCRIPT( BanIxa502 );
