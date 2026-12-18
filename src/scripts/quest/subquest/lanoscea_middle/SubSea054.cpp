#include "quest/QuestRoute.h"

using namespace Sapphire;

// Double Dealing
class SubSea054 : public ScriptAPI::QuestRoute
{
public:
  SubSea054() : QuestRoute( 66002 )
  {
    step( 0, Trigger::Talk, 1002626, { prompt( 0 ) } );
    step( 1, Trigger::Emote, 1002640, { dialogue( 1 ) } ).when( 12 );
    step( 2, Trigger::Talk, 1002641, { dialogue( 8 ) } ).count( Counter::AL, 3, 1 );
    step( 2, Trigger::Talk, 1002642, { dialogue( 11 ) } ).count( Counter::AL, 3, 2 );
    step( 2, Trigger::Talk, 1002643, { dialogue( 14 ) } ).count( Counter::AL, 3, 3 );
    step( 3, Trigger::Talk, 1002640, { dialogue( 18 ) } );
    step( 4, Trigger::Talk, 2001279 )
      .interact( 1 )
      .ambush( 1, { 3931777, 3931779 } )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 5, Trigger::Talk, 1002630, { prompt( 33 ), dialogue( 34 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( SeqFinish, Trigger::Talk, 1002626, { prompt( 36 ), rewards( 37 ) } );
  }
};

EXPOSE_SCRIPT( SubSea054 );
