#include "quest/QuestRoute.h"

using namespace Sapphire;

// Keeping the Spirit Alive
class ClsPgl200 : public ScriptAPI::QuestRoute
{
public:
  ClsPgl200() : QuestRoute( 66098 )
  {
    step( 0, Trigger::Talk, 1003817, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1003827, { dialogue( 1 ) } ).give( Counter::CH, 1 );
    step( 2, Trigger::Hit, 2001389, { dialogue( 3 ) } )
      .when( 53 )
      .count( Counter::AH, 3, 1 )
      .ambush( 1, { 3996145, 3996150 } )
      .give( Counter::BH, 1 );
    step( 2, Trigger::Hit, 2001390, { dialogue( 6 ) } )
      .when( 53 )
      .count( Counter::AH, 3, 2 )
      .ambush( 3, { 3996230, 3996232 } )
      .give( Counter::BH, 1 );
    step( 2, Trigger::Hit, 2001391, { dialogue( 9 ) } )
      .when( 53 )
      .count( Counter::AH, 3, 3 )
      .ambush( 5, { 4023653, 4023654, 4172347 } )
      .give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1003817, { prompt( 11 ), dialogue( 12 ) } ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 1003817, { prompt( 14 ) } ).challenge( 31 );
    step( SeqFinish, Trigger::Talk, 1003817, { rewards( 17 ) } );
  }
};

EXPOSE_SCRIPT( ClsPgl200 );
