#include "quest/classquest/ArrJobQuest.h"

using namespace Sapphire;

// Honor Lost
class JobPld350 : public ScriptAPI::ArrJobQuest
{
public:
  JobPld350() : ArrJobQuest( 66592 )
  {
    step( 0, Trigger::Talk, 1006747, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2002346, { dialogue( 2 ) } )
      .interact( 31 ).ambush( 1, { 4302894, 4302898, 4302901, 4302902, 4302903 } );
    step( SeqFinish, Trigger::Talk, 1006747, { rewards( 4 ), dialogue( 5 ) } );
  }
};

EXPOSE_SCRIPT( JobPld350 );
