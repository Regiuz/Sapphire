#include "quest/classquest/ArrJobQuest.h"

using namespace Sapphire;

// The Last Remnants
class JobSch350 : public ScriptAPI::ArrJobQuest
{
public:
  JobSch350() : ArrJobQuest( 66634 )
  {
    step( 0, Trigger::Talk, 1006757, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2002379, { dialogue( 2 ) } ).interact( 32 ).count( Counter::AL, 4, 1 );
    step( 1, Trigger::Talk, 2002380, { dialogue( 4 ) } ).interact( 32 ).count( Counter::AL, 4, 2 );
    step( 1, Trigger::Talk, 2002381, { dialogue( 6 ) } ).interact( 32 ).count( Counter::AL, 4, 3 );
    step( 1, Trigger::Talk, 2002382, { dialogue( 8 ) } ).interact( 32 ).count( Counter::AL, 4, 4 );
    step( 2, Trigger::Talk, 2002383, { dialogue( 11 ), dialogue( 12 ) } ).interact( 41 );
    step( SeqFinish, Trigger::Talk, 1006757, { rewards( 13 ), dialogue( 14 ) } );
  }
};

EXPOSE_SCRIPT( JobSch350 );
