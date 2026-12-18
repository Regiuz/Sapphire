#include "quest/QuestRoute.h"

using namespace Sapphire;

// Harder than Rock
class ClsPgl050 : public ScriptAPI::QuestRoute
{
public:
  ClsPgl050() : QuestRoute( 66090 )
  {
    step( 0, Trigger::Talk, 1003817, { prompt( 0 ) } ).give( Counter::DH, 1 );
    step( 1, Trigger::Talk, 2001280 ).interact( 1 ).count( Counter::AH, 5, 1 ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 2001281 ).interact( 1 ).count( Counter::AH, 5, 2 ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 2001282 ).interact( 1 ).count( Counter::AH, 5, 3 ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 2001283 ).interact( 1 ).count( Counter::AH, 5, 4 ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 2001285 ).interact( 1 ).count( Counter::AH, 5, 5 ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1003817, { prompt( 11 ), dialogue( 12 ) } ).give( Counter::CL, 1 );
    step( 3, Trigger::Hit, 2001541, { dialogue( 14 ) } )
      .when( 53 )
      .count( Counter::AH, 4, 1 )
      .ambush( 1, { 4068746 } )
      .give( Counter::BH, 4 );
    step( 3, Trigger::Hit, 2001542, { dialogue( 16 ) } )
      .when( 53 )
      .count( Counter::AH, 4, 2 )
      .ambush( 2, { 4068756 } )
      .give( Counter::BH, 4 );
    step( 3, Trigger::Hit, 2001543, { dialogue( 18 ) } )
      .when( 53 )
      .count( Counter::AH, 4, 3 )
      .ambush( 3, { 4068761 } )
      .give( Counter::BH, 4 );
    step( 3, Trigger::Hit, 2001544, { dialogue( 20 ) } )
      .when( 53 )
      .count( Counter::AH, 4, 4 )
      .ambush( 4, { 4068766 } )
      .give( Counter::BH, 4 );
    step( SeqFinish, Trigger::Talk, 1003817, { rewards( 22 ) } );
  }
};

EXPOSE_SCRIPT( ClsPgl050 );
