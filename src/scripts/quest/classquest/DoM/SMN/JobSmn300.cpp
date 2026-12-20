#include "quest/classquest/JobUnlockQuest.h"

using namespace Sapphire;

// Austerities of Flame
class JobSmn300 : public ScriptAPI::JobUnlockQuest
{
public:
  JobSmn300() : JobUnlockQuest( 66627 )
  {
    step( 0, Trigger::Talk, 1000909, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006756, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1006786, { prompt( 3 ) } ).challenge( 79 );
    step( 3, Trigger::Talk, 1006786, { dialogue( 6 ) } );
    step( SeqFinish, Trigger::Talk, 1006756, { rewards( 7 ), jobStone( 8 ) } );
  }
};

EXPOSE_SCRIPT( JobSmn300 );
