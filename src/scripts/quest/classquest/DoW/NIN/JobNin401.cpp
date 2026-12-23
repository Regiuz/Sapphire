#include "quest/classquest/ArrJobQuest.h"

using namespace Sapphire;

// Ninja Bathin'
class JobNin401 : public ScriptAPI::ArrJobQuest
{
public:
  JobNin401() : ArrJobQuest( 65753 )
  {
    step( 0, Trigger::Talk, 1010619, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2004930, { dialogue( 4 ) } ).interact( 12 );
    step( 2, Trigger::Talk, 1010622, { dialogue( 7 ) } ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1010623, { prompt( 9 ), dialogue( 10 ) } );
    step( 4, Trigger::Talk, 1010621, { dialogue( 15 ) } );
    step( 5, Trigger::Talk, 2004931, { prompt( 21 ) } ).interact( 12 ).challenge( 98 );
    step( SeqFinish, Trigger::Talk, 1010139, { rewards( 27 ) } );
  }
};

EXPOSE_SCRIPT( JobNin401 );
