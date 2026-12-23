#include "quest/classquest/ArrJobQuest.h"

using namespace Sapphire;

// The Beast Within
class JobSch500 : public ScriptAPI::ArrJobQuest
{
public:
  JobSch500() : ArrJobQuest( 66638 )
  {
    step( 0, Trigger::Talk, 1006757, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1007838, { prompt( 2 ) } ).challenge( 85 );
    step( 2, Trigger::Talk, 1007838, { dialogue( 8 ) } ).count( Counter::AL, 3, 1 );
    step( 2, Trigger::Talk, 1007846, { dialogue( 9 ) } ).count( Counter::AL, 3, 2 );
    step( 2, Trigger::Talk, 1007847, { dialogue( 10 ) } ).count( Counter::AL, 3, 3 );
    step( SeqFinish, Trigger::Talk, 1007849, { rewards( 12 ), dialogue( 13 ) } );
  }
};

EXPOSE_SCRIPT( JobSch500 );
