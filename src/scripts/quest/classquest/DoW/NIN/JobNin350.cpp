#include "quest/classquest/ArrJobQuest.h"

using namespace Sapphire;

// Killer Combinations
class JobNin350 : public ScriptAPI::ArrJobQuest
{
public:
  JobNin350() : ArrJobQuest( 65750 )
  {
    step( 0, Trigger::Talk, 1010140, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1010139, { rewards( 3 ), dialogue( 4 ) } );
  }
};

EXPOSE_SCRIPT( JobNin350 );
