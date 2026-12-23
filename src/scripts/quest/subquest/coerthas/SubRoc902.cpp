#include "quest/QuestRoute.h"

using namespace Sapphire;

// Leves of Whitebrim
class SubRoc902 : public ScriptAPI::QuestRoute
{
public:
  SubRoc902() : QuestRoute( 65553 )
  {
    step( 0, Trigger::Talk, 1002401, { prompt( 0 ), dialogue( 1 ), dialogue( 2 ) } );
    step( 1, Trigger::Talk, 1002401, { dialogue( 3 ) } ).waitForTrial();
    step( SeqFinish, Trigger::Talk, 1002401, { rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( SubRoc902 );
