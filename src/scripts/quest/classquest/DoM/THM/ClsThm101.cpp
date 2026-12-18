#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Threat of Paucity
class ClsThm101 : public ScriptAPI::QuestRoute
{
public:
  ClsThm101() : QuestRoute( 65885 )
  {
    step( 0, Trigger::Talk, 1001708, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1001710, { dialogue( 1 ) } );
    step( 2, Trigger::Kill, 160 ).when( 289 ).count( Counter::AL, 8 );
    step( 3, Trigger::Talk, 1001710, { dialogue( 2 ) } );
    step( 4, Trigger::Talk, 2001512, { dialogue( 4 ) } )
      .interact( 1 )
      .count( Counter::AH, 1 )
      .ambush( 1, { 4074136, 4184412 } )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 5, Trigger::Talk, 2001499 )
      .interact( 1 )
      .count( Counter::AH, 1 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( SeqFinish, Trigger::Talk, 1001710, { prompt( 11 ), rewards( 12 ) } );
  }
};

EXPOSE_SCRIPT( ClsThm101 );
