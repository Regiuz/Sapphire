#include "quest/classquest/ArrJobQuest.h"

using namespace Sapphire;

// Primal Burdens
class JobSmn500 : public ScriptAPI::ArrJobQuest
{
public:
  JobSmn500() : ArrJobQuest( 66632 )
  {
    step( 0, Trigger::Talk, 1006756, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006793, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1006794, { dialogue( 3 ) } );
    step( 3, Trigger::Range, 4302760, { prompt( 6 ) } ).challenge( 82 );
    step( 3, Trigger::Talk, 2002336, { prompt( 6 ) } ).challenge( 82 );
    step( 4, Trigger::Talk, 1006795, { dialogue( 11 ) } );
    step( SeqFinish, Trigger::Talk, 1006756, { rewards( 14 ) } );
  }
};

EXPOSE_SCRIPT( JobSmn500 );
