#include "quest/classquest/ArrJobQuest.h"

using namespace Sapphire;

// How to Quit You
class JobWar500 : public ScriptAPI::ArrJobQuest
{
public:
  JobWar500() : ArrJobQuest( 66590 )
  {
    step( 0, Trigger::Talk, 1006746, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006771, { prompt( 2 ) } ).challenge( 67 );
    step( 2, Trigger::Talk, 1006774, { dialogue( 12 ) } );
    step( SeqFinish, Trigger::Talk, 1006746, { rewards( 15 ), dialogue( 16 ) } );
  }
};

EXPOSE_SCRIPT( JobWar500 );
