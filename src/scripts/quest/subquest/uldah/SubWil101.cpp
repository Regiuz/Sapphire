#include "quest/QuestRoute.h"

using namespace Sapphire;

// Lend Me Your Ears Already
class SubWil101 : public ScriptAPI::QuestRoute
{
public:
  SubWil101() : QuestRoute( 66965 )
  {
    step( 0, Trigger::Talk, 1001301, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1001313, { dialogue( 2 ) } );
    step( 2, Trigger::Say, 1001313, { dialogue( 4 ) } );
    step( 3, Trigger::Say, 1001313, { dialogue( 6 ) } );
    step( 4, Trigger::Talk, 1001313, { dialogue( 7 ) } );
    step( 5, Trigger::Say, 1001313, { dialogue( 9 ) } );
    step( SeqFinish, Trigger::Say, 1001313, { rewards( 11 ) } );
  }
};

EXPOSE_SCRIPT( SubWil101 );
