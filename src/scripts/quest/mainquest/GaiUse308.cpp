#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Sylphlands Sting
class GaiUse308 : public ScriptAPI::QuestRoute
{
public:
  GaiUse308() : QuestRoute( 66985 )
  {
    step( 0, Trigger::Talk, 1009097, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::UseItem, 1009100, { dialogue( 3 ) } ).count( Counter::AL, 3, 1 );
    step( 1, Trigger::UseItem, 1009101, { dialogue( 6 ) } ).count( Counter::AL, 3, 2 );
    step( 1, Trigger::UseItem, 1009102, { dialogue( 9 ) } ).count( Counter::AL, 3, 3 );
    step( 2, Trigger::Talk, 1009103, { dialogue( 12 ) } );
    step( 3, Trigger::Talk, 1009098, { dialogue( 21 ) } );
    step( 4, Trigger::Talk, 1009098, { dialogue( 27 ) } );
    step( 5, Trigger::UseItem, 1009104, { dialogue( 40 ) } );
    step( 6, Trigger::Talk, 1009099, { dialogue( 41 ) } );
    step( SeqFinish, Trigger::Talk, 1009100, { rewards( 46 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse308 );
