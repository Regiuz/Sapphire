#include "IxalQuest.h"

using namespace Sapphire;

// Misdirected Woo
class BanIxa102 : public ScriptAPI::IxalQuest
{
public:
  BanIxa102() : IxalQuest( 67031 )
  {
    step( 0, Trigger::Talk, 1009211, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1000656, { dialogue( 2 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 2, Trigger::Talk, 1000172, { prompt( 4 ), dialogue( 5 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 3, Trigger::Talk, 1000656, { prompt( 8 ), dialogue( 9 ) } );
    delivery( SeqFinish, 1009211, { prompt( 12 ), rewards( 13 ) }, 8092 );
  }
};

EXPOSE_SCRIPT( BanIxa102 );
