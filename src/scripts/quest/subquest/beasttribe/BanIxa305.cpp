#include "IxalQuest.h"

using namespace Sapphire;

// A Long Way to the Top
class BanIxa305 : public ScriptAPI::IxalQuest
{
public:
  BanIxa305() : IxalQuest( 67054 )
  {
    step( 0, Trigger::Talk, 1009213, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1009219, { dialogue( 2 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 ).give( Counter::CH, 1 );
    step( 2, Trigger::Talk, 1006378, { prompt( 4 ), dialogue( 5 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 3, Trigger::Talk, 1009219, { prompt( 8 ), dialogue( 9 ) } );
    delivery( SeqFinish, 1009213, { prompt( 12 ), rewards( 13 ) }, 8104 );
  }
};

EXPOSE_SCRIPT( BanIxa305 );
