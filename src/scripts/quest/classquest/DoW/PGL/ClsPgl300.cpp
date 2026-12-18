#include "quest/QuestRoute.h"

using namespace Sapphire;

// Return of the Holyfist
class ClsPgl300 : public ScriptAPI::QuestRoute
{
public:
  ClsPgl300() : QuestRoute( 66103 )
  {
    step( 0, Trigger::Talk, 1003817, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1003830, { dialogue( 1 ) } );
    step( 2, Trigger::Kill, 357 ).when( 290 ).count( Counter::AL, 5 );
    step( 3, Trigger::Talk, 1003830, { prompt( 5 ) } ).challenge( 33 );
    step( 4, Trigger::Talk, 1003890, { prompt( 8 ) } ).challenge( 34 );
    step( SeqFinish, Trigger::Talk, 1003817, { rewards( 16 ) } );
  }
};

EXPOSE_SCRIPT( ClsPgl300 );
