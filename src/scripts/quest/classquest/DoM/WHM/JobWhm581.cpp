#include "quest/QuestRoute.h"

using namespace Sapphire;

// Trials of the Padjals
class JobWhm581 : public ScriptAPI::QuestRoute
{
public:
  JobWhm581() : QuestRoute( 67260 )
  {
    step( 0, Trigger::Talk, 1013627, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1006751, { prompt( 2 ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( JobWhm581 );
