#include "quest/classquest/ArrJobQuest.h"

using namespace Sapphire;

// A Slave to the Aether
class JobMnk400 : public ScriptAPI::ArrJobQuest
{
public:
  JobMnk400() : ArrJobQuest( 66599 )
  {
    step( 0, Trigger::Talk, 1006749, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1007874, { dialogue( 2 ) } ).give( Counter::BH, 1 );
    step( 2, Trigger::UseItem, 2002443, { dialogue( 4 ) } ).ambush( 1, { 4308269, 4308270, 4308271, 4308272 } );
    step( 3, Trigger::Talk, 2002444, { dialogue( 5 ), dialogue( 7 ) } )
      .interact( 1 ).give( Counter::BL, 1 ).give( Counter::CH, 1 );
    step( SeqFinish, Trigger::Talk, 1006749, { prompt( 8 ), rewards( 9 ), dialogue( 10 ) } );
  }
};

EXPOSE_SCRIPT( JobMnk400 );
