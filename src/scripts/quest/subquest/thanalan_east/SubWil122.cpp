#include "quest/QuestRoute.h"

using namespace Sapphire;

// Now Hiring
class SubWil122 : public ScriptAPI::QuestRoute
{
public:
  SubWil122() : QuestRoute( 66168 )
  {
    step( 0, Trigger::Talk, 1003939, { prompt( 0 ) } ).give( Counter::BH, 5 );
    step( 1, Trigger::UseItem, 2001423 ).count( Counter::AL, 5, 1 ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 1, Trigger::UseItem, 2001424 ).count( Counter::AL, 5, 2 ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 1, Trigger::UseItem, 2001425 ).count( Counter::AL, 5, 3 ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 1, Trigger::UseItem, 2001453 ).count( Counter::AL, 5, 4 ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 1, Trigger::UseItem, 2001454 ).count( Counter::AL, 5, 5 ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 2, Trigger::Talk, 1003939, { dialogue( 16 ) } ).give( Counter::DH, 1 ).give( Counter::DL, 1 );
    step( 3, Trigger::Talk, 1003952, { prompt( 27 ), dialogue( 28 ) } )
      .count( Counter::AH, 5, 1 )
      .give( Counter::BH, 5 )
      .give( Counter::BL, 5 );
    step( 3, Trigger::Talk, 1003953, { prompt( 31 ), dialogue( 32 ) } )
      .count( Counter::AH, 5, 2 )
      .give( Counter::BH, 5 )
      .give( Counter::BL, 5 );
    step( 3, Trigger::Talk, 1003954, { prompt( 35 ), dialogue( 36 ) } )
      .count( Counter::AH, 5, 3 )
      .give( Counter::BH, 5 )
      .give( Counter::BL, 5 );
    step( 3, Trigger::Talk, 1003955, { prompt( 39 ), dialogue( 40 ) } )
      .count( Counter::AH, 5, 4 )
      .give( Counter::BH, 5 )
      .give( Counter::BL, 5 );
    step( 3, Trigger::Talk, 1003956, { prompt( 43 ), dialogue( 44 ) } )
      .count( Counter::AH, 5, 5 )
      .give( Counter::BH, 5 )
      .give( Counter::BL, 5 );
    step( SeqFinish, Trigger::Talk, 1003939, { rewards( 47 ) } );
  }
};

EXPOSE_SCRIPT( SubWil122 );
