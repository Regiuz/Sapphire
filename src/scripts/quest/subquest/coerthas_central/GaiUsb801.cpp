#include "quest/QuestRoute.h"

using namespace Sapphire;

// Road to Redemption
class GaiUsb801 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb801() : QuestRoute( 66446 )
  {
    step( 0, Trigger::Talk, 1006384, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006407, { dialogue( 2 ) } ).ambush( 1, { 4293113 } );
    step( 1, Trigger::Talk, 1006408, { dialogue( 3 ) } ).withoutProgress();
    step( 2, Trigger::Talk, 1006408, { dialogue( 7 ) } ).count( Counter::AL, 3, 1 );
    step( 1, Trigger::Talk, 1006409, { dialogue( 4 ) } ).withoutProgress();
    step( 2, Trigger::Talk, 1006409, { dialogue( 9 ) } ).count( Counter::AL, 3, 2 );
    step( 1, Trigger::Talk, 1006410, { dialogue( 5 ) } ).withoutProgress();
    step( 2, Trigger::Talk, 1006410, { dialogue( 11 ) } ).count( Counter::AL, 3, 3 );
    step( 2, Trigger::Talk, 1006407, { dialogue( 12 ) } ).withoutProgress();
    step( 3, Trigger::Talk, 1006407, { dialogue( 14 ) } );
    step( SeqFinish, Trigger::Talk, 1006384, { rewards( 15 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb801 );
