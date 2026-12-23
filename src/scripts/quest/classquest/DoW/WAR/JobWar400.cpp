#include "quest/classquest/ArrJobQuest.h"

using namespace Sapphire;

// Curious Gorge Goes to Wineport
class JobWar400 : public ScriptAPI::ArrJobQuest
{
public:
  JobWar400() : ArrJobQuest( 66587 )
  {
    step( 0, Trigger::Talk, 1006746, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006764, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 2002307, { dialogue( 6 ) } )
      .interact( 41 ).ambush( 1, { 4295558, 4295561, 4295563, 4295564, 4295565, 4295566, 4295568, 4295569 } );
    step( 3, Trigger::Talk, 1006768, { dialogue( 10 ), dialogue( 12 ) } );
    step( 4, Trigger::Talk, 1006783, { dialogue( 16 ) } );
    step( SeqFinish, Trigger::Talk, 1006746, { rewards( 19 ), dialogue( 20 ) } );
  }
};

EXPOSE_SCRIPT( JobWar400 );
