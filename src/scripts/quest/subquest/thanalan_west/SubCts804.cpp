#include "quest/QuestRoute.h"

using namespace Sapphire;

// Where the Heart Is (The Goblet)
class SubCts804 : public ScriptAPI::QuestRoute
{
public:
  SubCts804() : QuestRoute( 66749 )
  {
    step( 0, Trigger::Talk, 1002001, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1005531, { dialogue( 2 ) } );
    step( 2, Trigger::Territory, 341 );
    step( 3, Trigger::Talk, 1005880, { dialogue( 5 ) } );
    step( SeqFinish, Trigger::Talk, 1002001, { rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( SubCts804 );
