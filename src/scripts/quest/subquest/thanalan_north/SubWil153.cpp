#include "quest/QuestRoute.h"

using namespace Sapphire;

// Leves of Camp Bluefog
class SubWil153 : public ScriptAPI::QuestRoute
{
public:
  SubWil153() : QuestRoute( 65551 )
  {
    step( 0, Trigger::Talk, 1002398, { prompt( 0 ), dialogue( 1 ), dialogue( 2 ) } );
    step( 1, Trigger::Talk, 1002398, { dialogue( 3 ) } ).waitForTrial();
    step( SeqFinish, Trigger::Talk, 1002398, { rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( SubWil153 );
