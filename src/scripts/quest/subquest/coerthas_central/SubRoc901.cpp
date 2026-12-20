#include "quest/QuestRoute.h"

using namespace Sapphire;

// Leves of the Observatorium
class SubRoc901 : public ScriptAPI::QuestRoute
{
public:
  SubRoc901() : QuestRoute( 65552 )
  {
    step( 0, Trigger::Talk, 1002384, { prompt( 0 ), dialogue( 1 ), dialogue( 2 ) } );
    step( 1, Trigger::Talk, 1002384, { dialogue( 3 ) } ).waitForTrial();
    step( SeqFinish, Trigger::Talk, 1002384, { rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( SubRoc901 );
