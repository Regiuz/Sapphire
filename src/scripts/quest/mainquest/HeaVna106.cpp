#include "quest/QuestRoute.h"

using namespace Sapphire;

// The First and Foremost
class HeaVna106 : public ScriptAPI::QuestRoute
{
public:
  HeaVna106() : QuestRoute( 67121 )
  {
    step( 0, Trigger::Talk, 1011236, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1011241, { dialogue( 2 ) } );
    step( 2, Trigger::Kill, 4803 ).when( 3471 ).count( Counter::AL, 3 );
    step( SeqFinish, Trigger::Talk, 1011241, { prompt( 5 ), rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna106 );
