#include "quest/classquest/JobUnlockQuest.h"

using namespace Sapphire;

// Pride and Duty (Will Take You from the Mountain)
class JobWar300 : public ScriptAPI::JobUnlockQuest
{
public:
  JobWar300() : JobUnlockQuest( 66585 )
  {
    step( 0, Trigger::Talk, 1000927, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1006761, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1006763, { prompt( 3 ) } ).challenge( 66 );
    step( 3, Trigger::Talk, 1006762, { dialogue( 6 ) } );
    step( SeqFinish, Trigger::Talk, 1006746, { rewards( 7 ), jobStone( 8 ) } );
  }
};

EXPOSE_SCRIPT( JobWar300 );
