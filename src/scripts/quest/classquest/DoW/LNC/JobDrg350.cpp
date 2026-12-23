#include "quest/classquest/ArrJobQuest.h"

using namespace Sapphire;

// Lance of Fury
class JobDrg350 : public ScriptAPI::ArrJobQuest
{
public:
  JobDrg350() : ArrJobQuest( 66604 )
  {
    step( 0, Trigger::Talk, 1006748, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1007856, { dialogue( 2 ) } ).ambush( 1, { 4307741 } );
    step( 2, Trigger::Talk, 1007856, { dialogue( 3 ) } );
    step( SeqFinish, Trigger::Talk, 1006748, { rewards( 4 ), dialogue( 5 ) } );
  }
};

EXPOSE_SCRIPT( JobDrg350 );
