#include "quest/classquest/ArrJobQuest.h"

using namespace Sapphire;

// Unfading Skies
class JobDrg400 : public ScriptAPI::ArrJobQuest
{
public:
  JobDrg400() : ArrJobQuest( 66605 )
  {
    step( 0, Trigger::Talk, 1006748, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1007857, { dialogue( 2 ) } ).ambush( 1, { 4307756, 4307752, 4307753, 4307754, 4307755 } );
    step( 2, Trigger::Talk, 1007857, { dialogue( 3 ) } );
    step( SeqFinish, Trigger::Talk, 1006748, { rewards( 4 ), dialogue( 5 ) } );
  }
};

EXPOSE_SCRIPT( JobDrg400 );
