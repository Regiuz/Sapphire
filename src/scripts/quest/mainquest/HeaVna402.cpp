#include "quest/QuestRoute.h"

using namespace Sapphire;

// Ill-weather Friends
class HeaVna402 : public ScriptAPI::QuestRoute
{
public:
  HeaVna402() : QuestRoute( 67174 )
  {
    step( 0, Trigger::Talk, 1012751, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1013381, { dialogue( 6 ) } );
    step( 2, Trigger::Talk, 1013340, { dialogue( 10 ) } ).count( Counter::AL, 3, 1 );
    step( 2, Trigger::Talk, 1013341, { dialogue( 12 ) } ).count( Counter::AL, 3, 2 );
    step( 2, Trigger::Talk, 1013342, { dialogue( 14 ) } ).count( Counter::AL, 3, 3 );
    step( SeqFinish, Trigger::Talk, 1013332, { rewards( 18 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna402 );
