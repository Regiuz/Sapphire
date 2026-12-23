#include "quest/classquest/ArrJobQuest.h"

using namespace Sapphire;

// Power Struggles
class JobPld400 : public ScriptAPI::ArrJobQuest
{
public:
  JobPld400() : ArrJobQuest( 66593 )
  {
    step( 0, Trigger::Talk, 1006747, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2002347, { dialogue( 2 ) } )
      .interact( 31 ).ambush( 1, { 4302963, 4302966, 4302970, 4302971, 4302973 } );
    step( SeqFinish, Trigger::Talk, 1006747, { rewards( 4 ), dialogue( 5 ) } );
  }
};

EXPOSE_SCRIPT( JobPld400 );
