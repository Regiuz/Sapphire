#include "quest/QuestRoute.h"

using namespace Sapphire;

// Meet, Greet, and Deceit
class SubSea075 : public ScriptAPI::QuestRoute
{
public:
  SubSea075() : QuestRoute( 66023 )
  {
    step( 0, Trigger::Talk, 1000980, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1000981, { dialogue( 2 ) } );
    step( 2, Trigger::Say, 1000981, { dialogue( 4 ) } );
    step( 3, Trigger::Say, 1000981, { dialogue( 6 ) } );
    step( 4, Trigger::Talk, 1000984, { dialogue( 7 ) } );
    step( 5, Trigger::Say, 1000984, { dialogue( 9 ) } );
    step( SeqFinish, Trigger::Say, 1000984, { rewards( 11 ) } );
  }
};

EXPOSE_SCRIPT( SubSea075 );
