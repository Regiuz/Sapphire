#include "quest/classquest/JobUnlockQuest.h"

using namespace Sapphire;

// Seer Folly
class JobWhm300 : public ScriptAPI::JobUnlockQuest
{
public:
  JobWhm300() : JobUnlockQuest( 66615 )
  {
    step( 0, Trigger::Talk, 1000692, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1007850, { prompt( 2 ) } ).challenge( 75 );
    step( SeqFinish, Trigger::Talk, 1006751, { rewards( 6 ), jobStone( 7 ) } );
  }
};

EXPOSE_SCRIPT( JobWhm300 );
