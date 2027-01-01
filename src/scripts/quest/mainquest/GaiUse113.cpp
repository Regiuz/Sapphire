#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Things We Do for Tea
class GaiUse113 : public ScriptAPI::QuestRoute
{
public:
  GaiUse113() : QuestRoute( 66723 )
  {
    step( 0, Trigger::Talk, 1003785, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006429, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1006428, { dialogue( 4 ) } );
    // Start at unused enemy flags 5/7 so old-save flags 1-4 cannot suppress ambush spawns.
    step( 3, Trigger::Talk, 2002854 ).interact( 21 ).count( Counter::AL, 4, 1 );
    step( 3, Trigger::Talk, 2002855 ).interact( 21 ).count( Counter::AL, 4, 2 );
    step( 3, Trigger::Talk, 2002856 ).interact( 21 ).count( Counter::AL, 4, 3 ).ambush( 5, { 4495061, 4495062 } );
    step( 3, Trigger::Talk, 2002857 ).interact( 21 ).count( Counter::AL, 4, 4 ).ambush( 7, { 4495064, 4495065 } );
    step( SeqFinish, Trigger::Talk, 1003785, { prompt( 16 ), rewards( 17 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse113 );
