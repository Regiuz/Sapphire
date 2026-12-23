#include "quest/classquest/ArrJobQuest.h"

using namespace Sapphire;

// Once Upon a Time in Doma
class JobNin351 : public ScriptAPI::ArrJobQuest
{
public:
  JobNin351() : ArrJobQuest( 65751 )
  {
    step( 0, Trigger::Talk, 1010139, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Hit, 2004928 ).when( 2267 );
    step( 2, Trigger::Talk, 1010615, { dialogue( 9 ) } );
    step( 3, Trigger::Hit, 2004929 ).when( 2266 );
    step( 4, Trigger::Talk, 1010615, { dialogue( 19 ) } );
    step( 5, Trigger::Talk, 1010618, { prompt( 23 ) } ).challenge( 97 );
    step( 6, Trigger::Talk, 1010618, { dialogue( 29 ) } );
    step( SeqFinish, Trigger::Talk, 1010139, { rewards( 31 ) } );
  }
};

EXPOSE_SCRIPT( JobNin351 );
