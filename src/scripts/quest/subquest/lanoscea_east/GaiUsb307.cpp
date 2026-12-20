#include "quest/QuestRoute.h"

using namespace Sapphire;

// Battle Scars
class GaiUsb307 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb307() : QuestRoute( 66384 )
  {
    step( 0, Trigger::Talk, 1006312, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2002059, { dialogue( 2 ) } )
      .count( Counter::AH, 3 ).mark( Counter::AL ).interact( 1 ).collect( Counter::CH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2002060, { dialogue( 4 ) } )
      .count( Counter::AH, 3 ).mark( Counter::BH ).interact( 1 ).collect( Counter::CH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2002061, { dialogue( 6 ) } )
      .count( Counter::AH, 3 ).mark( Counter::BL ).interact( 1 ).collect( Counter::CH ).give( Counter::BH, 3 );
    step( SeqFinish, Trigger::Talk, 1006305, { prompt( 8 ), rewards( 9 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb307 );
