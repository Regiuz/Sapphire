#include "quest/QuestRoute.h"

using namespace Sapphire;

// Leves of Camp Drybone
class SubWil151 : public ScriptAPI::QuestRoute
{
public:
  SubWil151() : QuestRoute( 66224 )
  {
    step( 0, Trigger::Talk, 1001799, { prompt( 0 ), dialogue( 1 ), dialogue( 2 ) } );
    step( 1, Trigger::Talk, 1001799, { dialogue( 3 ) } ).waitForTrial();
    step( SeqFinish, Trigger::Talk, 1001799, { rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( SubWil151 );
