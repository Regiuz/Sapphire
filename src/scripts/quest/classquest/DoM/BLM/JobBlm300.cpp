#include "quest/classquest/JobUnlockQuest.h"

using namespace Sapphire;

// Taking the Black
class JobBlm300 : public ScriptAPI::JobUnlockQuest
{
public:
  JobBlm300() : JobUnlockQuest( 66609 )
  {
    step( 0, Trigger::Talk, 1002279, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2002533 )
      .interact( 32 )
      .count( Counter::AH, 1 )
      .ambush( 1, { 4308050, 4308051, 4308052 } )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 2, Trigger::UseItem, 2002429, { dialogue( 3 ), dialogue( 5, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } )
      .give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1002279, { dialogue( 6, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } )
      .give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006752, { rewards( 7 ), jobStone( 8 ) } );
  }
};

EXPOSE_SCRIPT( JobBlm300 );
