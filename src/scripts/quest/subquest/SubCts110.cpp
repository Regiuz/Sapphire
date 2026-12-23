#include "quest/QuestRoute.h"

using namespace Sapphire;

// Not Easy Being Green
class SubCts110 : public ScriptAPI::QuestRoute
{
public:
  SubCts110() : QuestRoute( 65967 )
  {
    step( 0, Trigger::Talk, 1006975, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1011262, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1006356, { dialogue( 5 ) } );
    awaitDuty( 3 );
    step( SeqFinish, Trigger::Talk, 1011262, { rewards( 11 ) } );
  }
};

EXPOSE_SCRIPT( SubCts110 );
