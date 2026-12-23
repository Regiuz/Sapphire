#include "IxalQuest.h"

using namespace Sapphire;

// Leave Nothing to Waste
class BanIxa504 : public ScriptAPI::IxalQuest
{
public:
  BanIxa504() : IxalQuest( 67048 )
  {
    step( 0, Trigger::Talk, 1009215, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1009220, { dialogue( 2 ) } ).give( Counter::BH, 1 );
    step( 2, Trigger::Kill, 140 ).when( 237 ).count( Counter::BL, 1 ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 3, Trigger::Talk, 1009220, { prompt( 6 ), dialogue( 7 ) } );
    delivery( SeqFinish, 1009215, { prompt( 9 ), rewards( 10 ) }, 8115 );
  }
};

EXPOSE_SCRIPT( BanIxa504 );
