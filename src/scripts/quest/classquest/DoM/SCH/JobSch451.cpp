#include "quest/classquest/ArrJobQuest.h"

using namespace Sapphire;

// For Your Fellow Man
class JobSch451 : public ScriptAPI::ArrJobQuest
{
public:
  JobSch451() : ArrJobQuest( 66637 )
  {
    step( 0, Trigger::Talk, 1006757, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006332, { dialogue( 2 ) } );
    step( 2, Trigger::Hit, 1007844 ).when( 187 ).count( Counter::AL, 5, 1 );
    step( 2, Trigger::Hit, 1007843 ).when( 187 ).count( Counter::AL, 5, 2 );
    step( 2, Trigger::Hit, 1007842 ).when( 187 ).count( Counter::AL, 5, 3 );
    step( 2, Trigger::Hit, 1007841 ).when( 187 ).count( Counter::AL, 5, 4 ).ambush( 1, { 4306098 } );
    step( 2, Trigger::Hit, 1007840 ).when( 187 ).count( Counter::AL, 5, 5 ).ambush( 2, { 4306102 } );
    step( 3, Trigger::Talk, 1006332, { dialogue( 18 ) } );
    step( SeqFinish, Trigger::Talk, 1006757, { rewards( 23 ), dialogue( 24 ) } );
  }
};

EXPOSE_SCRIPT( JobSch451 );
