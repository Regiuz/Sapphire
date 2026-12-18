#include "quest/QuestRoute.h"

using namespace Sapphire;

// Leves of Moraby
class SubSea903 : public ScriptAPI::QuestRoute
{
public:
  SubSea903() : QuestRoute( 66231 )
  {
    step( 0, Trigger::Talk, 1004347, { prompt( 0 ), dialogue( 1 ), dialogue( 2 ) } );
    step( 1, Trigger::Talk, 1004347, { dialogue( 3 ) } ).waitForTrial();
    step( SeqFinish, Trigger::Talk, 1004347, { rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( SubSea903 );
