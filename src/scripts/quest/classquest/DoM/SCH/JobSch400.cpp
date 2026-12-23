#include "quest/classquest/ArrJobQuest.h"

using namespace Sapphire;

// The Consequences of Anger
class JobSch400 : public ScriptAPI::ArrJobQuest
{
public:
  JobSch400() : ArrJobQuest( 66635 )
  {
    step( 0, Trigger::Talk, 1006757, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1007837, { prompt( 2 ) } ).challenge( 84 );
    step( 2, Trigger::Talk, 1007845, { dialogue( 6 ) } );
    step( SeqFinish, Trigger::Talk, 1006757, { rewards( 7 ), dialogue( 8 ) } );
  }
};

EXPOSE_SCRIPT( JobSch400 );
