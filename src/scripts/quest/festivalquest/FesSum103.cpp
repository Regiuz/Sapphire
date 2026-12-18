#include "quest/QuestRoute.h"

using namespace Sapphire;

// What's in the Dish
class FesSum103 : public ScriptAPI::QuestRoute
{
public:
  FesSum103() : QuestRoute( 67662 )
  {
    step( 0, Trigger::Talk, 1015614, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1003585, { prompt( 3 ) } ).travel( 137, 5049372, true );
    step( SeqFinish, Trigger::Talk, 1015614, { prompt( 4 ), rewards( 5 ) } );
  }
};

EXPOSE_SCRIPT( FesSum103 );
