#include "quest/QuestRoute.h"

using namespace Sapphire;

// Leves of Saint Coinach's Find
class SubLak901 : public ScriptAPI::QuestRoute
{
public:
  SubLak901() : QuestRoute( 65554 )
  {
    step( 0, Trigger::Talk, 1004348, { prompt( 0 ), dialogue( 1 ), dialogue( 2 ) } );
    step( 1, Trigger::Talk, 1004348, { dialogue( 3 ) } ).waitForTrial();
    step( SeqFinish, Trigger::Talk, 1004348, { rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( SubLak901 );
