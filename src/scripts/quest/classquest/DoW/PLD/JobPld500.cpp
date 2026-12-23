#include "quest/classquest/ArrJobQuest.h"

using namespace Sapphire;

// Keeping the Oath
class JobPld500 : public ScriptAPI::ArrJobQuest
{
public:
  JobPld500() : ArrJobQuest( 66596 )
  {
    step( 0, Trigger::Talk, 1006747, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1007829, { dialogue( 2 ) } );
    step( 2, Trigger::Range, 4303342, { prompt( 3 ) } ).challenge( 69 );
    step( SeqFinish, Trigger::Talk, 1006747, { rewards( 12 ) } );
  }
};

EXPOSE_SCRIPT( JobPld500 );
