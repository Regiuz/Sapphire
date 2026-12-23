#include "IxalQuest.h"

using namespace Sapphire;

// Reach for the Starboard
class BanIxa401 : public ScriptAPI::IxalQuest
{
public:
  BanIxa401() : IxalQuest( 67034 )
  {
    step( 0, Trigger::Talk, 1009214, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1009214, { dialogue( 2 ) } ).withoutProgress();
    step( 2, Trigger::Talk, 1009635, { prompt( 3 ), dialogue( 4 ) } ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1009218, { prompt( 6 ), dialogue( 7 ) } );
    delivery( SeqFinish, 1009214, { prompt( 9 ), rewards( 10 ) }, 8105 );
  }
};

EXPOSE_SCRIPT( BanIxa401 );
