#include "quest/QuestRoute.h"

using namespace Sapphire;

// Leves of Swiftperch
class SubSea901 : public ScriptAPI::QuestRoute
{
public:
  SubSea901() : QuestRoute( 66229 )
  {
    step( 0, Trigger::Talk, 1000970, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1001788, { dialogue( 1 ), dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1001788, { dialogue( 3 ) } ).waitForTrial();
    step( SeqFinish, Trigger::Talk, 1001788, { rewards( 7 ) } );
  }
};

EXPOSE_SCRIPT( SubSea901 );
