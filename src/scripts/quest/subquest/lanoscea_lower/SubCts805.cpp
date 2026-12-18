#include "quest/QuestRoute.h"

using namespace Sapphire;

// Where the Heart Is (Mist)
class SubCts805 : public ScriptAPI::QuestRoute
{
public:
  SubCts805() : QuestRoute( 66750 )
  {
    step( 0, Trigger::Talk, 1002579, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1005529, { dialogue( 2 ) } );
    step( 2, Trigger::Territory, 339 );
    step( 3, Trigger::Talk, 1005881, { dialogue( 5 ) } );
    step( SeqFinish, Trigger::Talk, 1002579, { rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( SubCts805 );
