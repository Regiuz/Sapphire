#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Hidden Chapter
class ClsThm250 : public ScriptAPI::QuestRoute
{
public:
  ClsThm250() : QuestRoute( 65888 )
  {
    step( 0, Trigger::Talk, 1001709, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1001708, { dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1002307, { dialogue( 2 ) } )
      .count( Counter::AL, 3, 1 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 2, Trigger::Talk, 1002308, { dialogue( 4 ) } )
      .count( Counter::AL, 3, 2 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 2, Trigger::Talk, 1002309, { dialogue( 6 ) } )
      .count( Counter::AL, 3, 3 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 3, Trigger::Talk, 1001708, { prompt( 8 ), dialogue( 9 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 4, Trigger::Talk, 1001709, { prompt( 13 ), dialogue( 14 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 5, Trigger::Talk, 1002310, { prompt( 15 ) } ).challenge( 42 );
    step( SeqFinish, Trigger::Talk, 1001708, { rewards( 22 ) } );
  }
};

EXPOSE_SCRIPT( ClsThm250 );
