#include "quest/classquest/ArrJobQuest.h"

using namespace Sapphire;

// Embracing the Beast
class JobWar350 : public ScriptAPI::ArrJobQuest
{
public:
  JobWar350() : ArrJobQuest( 66586 )
  {
    step( 0, Trigger::Talk, 1006746, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1004962, { dialogue( 2 ) } ).count( Counter::AL, 3, 1 );
    step( 1, Trigger::Talk, 1006288, { dialogue( 3 ) } ).count( Counter::AL, 3, 2 );
    step( 1, Trigger::Talk, 1006735, { dialogue( 4 ) } ).count( Counter::AL, 3, 3 );
    step( 2, Trigger::Range, 4296320, { dialogue( 5 ) } ).ambush( 1, { 4296343 } );
    step( SeqFinish, Trigger::Talk, 1006746, { rewards( 18 ), dialogue( 19 ) } );
  }
};

EXPOSE_SCRIPT( JobWar350 );
