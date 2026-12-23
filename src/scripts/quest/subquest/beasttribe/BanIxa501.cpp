#include "IxalQuest.h"

using namespace Sapphire;

// Crazy Like the Pox
class BanIxa501 : public ScriptAPI::IxalQuest
{
public:
  BanIxa501() : IxalQuest( 67045 )
  {
    step( 0, Trigger::Talk, 1009215, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1009220, { dialogue( 2 ) } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1009215, { dialogue( 5 ) } ).withoutProgress();
    step( 3, Trigger::Talk, 1009220, { prompt( 6 ), dialogue( 7 ) } );
    delivery( SeqFinish, 1009215, { prompt( 9 ), rewards( 10 ) }, 8112 );
  }
};

EXPOSE_SCRIPT( BanIxa501 );
