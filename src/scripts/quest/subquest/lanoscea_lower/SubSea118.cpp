#include "quest/QuestRoute.h"

using namespace Sapphire;

// Righting the Shipwright
class SubSea118 : public ScriptAPI::QuestRoute
{
public:
  SubSea118() : QuestRoute( 65951 )
  {
    step( 0, Trigger::Talk, 1002274, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1002456, { dialogue( 1 ) } );
    step( 2, Trigger::Talk, 2000769 )
      .interact( 6 )
      .count( Counter::AL, 1, 1 )
      .ambush( 1, { 3781826 } )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 )
      .give( Counter::CH, 1 );
    step( 2, Trigger::Talk, 2000770 )
      .interact( 6 )
      .count( Counter::BH, 1, 2 )
      .ambush( 2, { 3781831 } )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 )
      .give( Counter::CH, 1 );
    step( 2, Trigger::Talk, 2000771 )
      .interact( 6 )
      .count( Counter::BL, 1, 3 )
      .ambush( 3, { 3781834 } )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 )
      .give( Counter::CH, 1 );
    step( 3, Trigger::Talk, 1002456, { prompt( 21 ), dialogue( 22 ) } )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 )
      .give( Counter::CH, 1 );
    step( SeqFinish, Trigger::Talk, 1002238, { rewards( 24 ) } );
  }
};

EXPOSE_SCRIPT( SubSea118 );
