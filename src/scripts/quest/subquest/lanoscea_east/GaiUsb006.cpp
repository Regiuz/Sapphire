#include "quest/QuestRoute.h"

using namespace Sapphire;

// Costa Beach Party
class GaiUsb006 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb006() : QuestRoute( 66349 )
  {
    step( 0, Trigger::Talk, 1006273, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006274, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1006275, { dialogue( 5 ) } ).count( Counter::AL, 4, 1 );
    step( 2, Trigger::Talk, 1006276, { dialogue( 6 ) } ).count( Counter::AL, 4, 2 );
    step( 2, Trigger::Talk, 1006277, { dialogue( 7 ) } ).count( Counter::AL, 4, 3 );
    step( 2, Trigger::Talk, 1006278, { dialogue( 8 ) } ).count( Counter::AL, 4, 4 );
    step( SeqFinish, Trigger::Talk, 1006273, { rewards( 12 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb006 );
