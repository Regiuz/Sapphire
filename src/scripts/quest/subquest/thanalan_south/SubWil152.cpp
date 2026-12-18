#include "quest/QuestRoute.h"

using namespace Sapphire;

// Leves of Little Ala Mhigo
class SubWil152 : public ScriptAPI::QuestRoute
{
public:
  SubWil152() : QuestRoute( 66228 )
  {
    step( 0, Trigger::Talk, 1002365, { prompt( 0 ), dialogue( 1 ), dialogue( 2 ) } );
    step( 1, Trigger::Talk, 1002365, { dialogue( 3 ) } ).waitForTrial();
    step( SeqFinish, Trigger::Talk, 1002365, { rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( SubWil152 );
