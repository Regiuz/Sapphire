#include "quest/classquest/ArrJobQuest.h"

using namespace Sapphire;

// The Archer's Anthem
class JobBrd350 : public ScriptAPI::ArrJobQuest
{
public:
  JobBrd350() : ArrJobQuest( 66622 )
  {
    step( 0, Trigger::Talk, 1006750, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2002366, { dialogue( 2 ) } ).interact( 12 ).ambush( 1, { 4305637, 4305638, 4305639 } );
    step( SeqFinish, Trigger::Talk, 1006750, { rewards( 4 ), dialogue( 5 ) } );
  }
};

EXPOSE_SCRIPT( JobBrd350 );
