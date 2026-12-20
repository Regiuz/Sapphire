#include "quest/classquest/JobUnlockQuest.h"

using namespace Sapphire;

// Peasants by Day, Ninjas by Night
class JobNin300 : public ScriptAPI::JobUnlockQuest
{
public:
  JobNin300() : JobUnlockQuest( 65748 )
  {
    step( 0, Trigger::Talk, 1009943, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1010602, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1010603, { dialogue( 3 ) } ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1010607, { dialogue( 4 ) } ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 1010611, { dialogue( 8 ) } );
    step( 5, Trigger::Talk, 1010615, { dialogue( 15, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 6, Trigger::Talk, 1010601, { prompt( 22 ) } );
    step( SeqFinish, Trigger::Talk, 1010139, { rewards( 26 ), jobStone( 27 ) } );
  }
};

EXPOSE_SCRIPT( JobNin300 );
