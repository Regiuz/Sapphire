#include "quest/classquest/ArrJobQuest.h"

using namespace Sapphire;

// Into the Dragon's Maw
class JobDrg500 : public ScriptAPI::ArrJobQuest
{
public:
  JobDrg500() : ArrJobQuest( 66608 )
  {
    step( 0, Trigger::Talk, 1006748, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Range, 4307802, { prompt( 2 ) } ).challenge( 72 );
    step( SeqFinish, Trigger::Talk, 1006748, { rewards( 5 ) } );
  }
};

EXPOSE_SCRIPT( JobDrg500 );
