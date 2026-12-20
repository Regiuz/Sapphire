#include "quest/QuestRoute.h"

using namespace Sapphire;

// Rock of Rancor
class GaiUsa803 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa803() : QuestRoute( 66323 )
  {
    step( 0, Trigger::Talk, 1006241, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 2001983, { dialogue( 2 ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2001983, { dialogue( 3 ) } );
    step( 2, Trigger::Talk, 2001984, { dialogue( 4 ) } )
      .count( Counter::AH, 5 ).mark( Counter::AL ).interact( 3 ).collect( Counter::DL ).give( Counter::BL, 5 );
    step( 2, Trigger::Talk, 2001985, { dialogue( 6 ) } )
      .count( Counter::AH, 5 ).mark( Counter::BH ).interact( 3 ).collect( Counter::DL ).give( Counter::BL, 5 );
    step( 2, Trigger::Talk, 2001986, { dialogue( 8 ) } )
      .count( Counter::AH, 5 ).mark( Counter::BL ).interact( 3 ).collect( Counter::DL ).give( Counter::BL, 5 );
    step( 2, Trigger::Talk, 2001987, { dialogue( 10 ) } )
      .count( Counter::AH, 5 ).mark( Counter::CH ).interact( 3 ).collect( Counter::DL ).give( Counter::BL, 5 );
    step( 2, Trigger::Talk, 2001988, { dialogue( 12 ) } )
      .count( Counter::AH, 5 ).mark( Counter::CL ).interact( 3 ).collect( Counter::DL ).give( Counter::BL, 5 );
    step( SeqFinish, Trigger::Talk, 1006241, { prompt( 14 ), rewards( 15 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa803 );
