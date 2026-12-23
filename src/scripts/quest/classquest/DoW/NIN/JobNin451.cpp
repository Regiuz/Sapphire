#include "quest/classquest/ArrJobQuest.h"

using namespace Sapphire;

// The Crow Knows
class JobNin451 : public ScriptAPI::ArrJobQuest
{
public:
  JobNin451() : ArrJobQuest( 65769 )
  {
    step( 0, Trigger::Talk, 1010628, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1010629, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1010630, { dialogue( 7 ) } ).interact( 35 );
    step( 3, Trigger::Talk, 1010631, { prompt( 9 ) } ).challenge( 99 );
    step( SeqFinish, Trigger::Talk, 1010139, { rewards( 18 ) } );
  }
};

EXPOSE_SCRIPT( JobNin451 );
