#include "quest/classquest/JobUnlockQuest.h"

using namespace Sapphire;

// Paladin's Pledge
class JobPld300 : public ScriptAPI::JobUnlockQuest
{
public:
  JobPld300() : JobUnlockQuest( 66591 )
  {
    step( 0, Trigger::Talk, 1002277, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006747, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 2002344, { dialogue( 4 ) } )
      .interact( 32 )
      .count( Counter::AH, 1 )
      .ambush( 1, { 4302782, 4302786, 4302787 } )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 )
      .give( Counter::CH, 1 );
    step( 3, Trigger::UseItem, 2002345, { dialogue( 5 ), dialogue( 7, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 4, Trigger::Talk, 1006747, { prompt( 10 ), dialogue( 11 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006747, { prompt( 14 ), rewards( 15 ), jobStone( 16 ) } );
  }
};

EXPOSE_SCRIPT( JobPld300 );
