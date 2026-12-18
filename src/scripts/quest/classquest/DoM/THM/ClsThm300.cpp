#include "quest/QuestRoute.h"

using namespace Sapphire;

// Facing Your Demons
class ClsThm300 : public ScriptAPI::QuestRoute
{
public:
  ClsThm300() : QuestRoute( 65889 )
  {
    step( 0, Trigger::Talk, 1001708, { prompt( 0 ) } ).give( Counter::CH, 1 );
    step( 1, Trigger::Talk, 1004070, { prompt( 1 ), dialogue( 2 ) } )
      .count( Counter::AH, 3, 1 )
      .give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1004096, { prompt( 3 ), dialogue( 4 ) } )
      .count( Counter::AH, 3, 2 )
      .give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1004094, { prompt( 5 ), dialogue( 6 ) } )
      .count( Counter::AH, 3, 3 )
      .give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1002316, { dialogue( 7 ) } ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1002315, { dialogue( 8 ) } ).ambush( 1, { 4184423 } ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 1002315, { dialogue( 17 ) } ).give( Counter::BH, 1 );
    step( 5, Trigger::Talk, 1002317, { prompt( 20 ) } ).challenge( 43 );
    step( SeqFinish, Trigger::Talk, 1001708, { rewards( 27 ) } );
  }
};

EXPOSE_SCRIPT( ClsThm300 );
