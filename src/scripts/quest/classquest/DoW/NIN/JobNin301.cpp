#include "quest/QuestRoute.h"

using namespace Sapphire;

// My First Mudra
class JobNin301 : public ScriptAPI::QuestRoute
{
public:
  JobNin301() : QuestRoute( 65749 )
  {
    step( 0, Trigger::Talk, 1010139, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Hit, 2004927 ).when( 2265 );
    step( 2, Trigger::Talk, 1010616, { dialogue( 9 ) } );
    step( 3, Trigger::Talk, 1010616, { prompt( 13 ) } ).challenge( 96 );
    step( SeqFinish, Trigger::Talk, 1010616, { rewards( 19 ) } );
  }
};

EXPOSE_SCRIPT( JobNin301 );
