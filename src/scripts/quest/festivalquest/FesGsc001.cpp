#include "quest/QuestRoute.h"

using namespace Sapphire;

// And Then There Were Some
class FesGsc001 : public ScriptAPI::QuestRoute
{
public:
  FesGsc001() : QuestRoute( 67669 )
  {
    step( 0, Trigger::Talk, 1016998, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1016999, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1017037, { dialogue( 6 ) } ).count( Counter::BL, 1, 1 );
    step( 2, Trigger::Talk, 1017038, { dialogue( 10 ) } ).count( Counter::AL, 1, 2 );
    step( 2, Trigger::Talk, 1017039, { dialogue( 14 ) } ).count( Counter::BH, 1, 3 );
    step( 3, Trigger::Talk, 1017051, { dialogue( 19 ) } );
    step( 4, Trigger::Talk, 1017051, { dialogue( 26 ) } );
    step( 5, Trigger::Talk, 1017043, { dialogue( 40 ) } );
    step( SeqFinish, Trigger::Talk, 1016998, { rewards( 44 ) } );
  }
};

EXPOSE_SCRIPT( FesGsc001 );
