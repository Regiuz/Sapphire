#include "IxalQuest.h"

using namespace Sapphire;

// A High Wind in Ishgard
class BanIxa604 : public ScriptAPI::IxalQuest
{
public:
  BanIxa604() : IxalQuest( 67059 )
  {
    step( 0, Trigger::Talk, 1009216, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1009204, { dialogue( 2 ) } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1009648, { prompt( 4 ), dialogue( 5 ) } ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1009221, { prompt( 8 ), dialogue( 9 ) } );
    delivery( SeqFinish, 1009216, { prompt( 12 ), rewards( 13 ) }, 8123 );
  }
};

EXPOSE_SCRIPT( BanIxa604 );
