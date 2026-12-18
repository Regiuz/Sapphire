#include "quest/QuestRoute.h"

using namespace Sapphire;

// Much Ado about Dodos
class SubSea068 : public ScriptAPI::QuestRoute
{
public:
  SubSea068() : QuestRoute( 66016 )
  {
    step( 0, Trigger::Talk, 1002657, { prompt( 0 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1002660, { dialogue( 1 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 2, Trigger::UseItem, 1002661, { dialogue( 2 ) } )
      .count( Counter::AL, 3, 1 )
      .give( Counter::BH, 3 )
      .give( Counter::BL, 3 );
    step( 2, Trigger::UseItem, 1002687, { dialogue( 3 ) } )
      .count( Counter::AL, 3, 2 )
      .give( Counter::BH, 3 )
      .give( Counter::BL, 3 );
    step( 2, Trigger::UseItem, 1002688, { dialogue( 4 ) } )
      .count( Counter::AL, 3, 3 )
      .give( Counter::BH, 3 )
      .give( Counter::BL, 3 );
    step( SeqFinish, Trigger::Talk, 1002657, { prompt( 8 ), rewards( 9 ) } );
  }
};

EXPOSE_SCRIPT( SubSea068 );
