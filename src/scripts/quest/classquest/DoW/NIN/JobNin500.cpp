#include "quest/classquest/ArrJobQuest.h"

using namespace Sapphire;

// Master and Student
class JobNin500 : public ScriptAPI::ArrJobQuest
{
public:
  JobNin500() : ArrJobQuest( 65770 )
  {
    step( 0, Trigger::Talk, 1010139, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1010632, { dialogue( 5 ) } );
    step( 2, Trigger::Talk, 1010633, { dialogue( 6 ) } );
    step( 3, Trigger::Talk, 1010634, { dialogue( 7 ) } );
    step( 4, Trigger::Talk, 1002515, { dialogue( 10 ) } );
    step( 5, Trigger::Talk, 2004935, { prompt( 9 ) } ).interact( 12 ).challenge( 100 );
    step( SeqFinish, Trigger::Talk, 1010139, { rewards( 11 ), dialogue( 12 ) } );
  }
};

EXPOSE_SCRIPT( JobNin500 );
