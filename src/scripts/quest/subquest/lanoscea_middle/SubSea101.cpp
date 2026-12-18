#include "quest/QuestRoute.h"

using namespace Sapphire;

// Courier for a Day
class SubSea101 : public ScriptAPI::QuestRoute
{
public:
  SubSea101() : QuestRoute( 65934 )
  {
    step( 0, Trigger::Talk, 1003239, { prompt( 0 ) } ).give( Counter::BL, 1 ).give( Counter::CH, 1 );
    step( 1, Trigger::Talk, 1003240, { prompt( 1 ), dialogue( 100 ) } )
      .count( Counter::AL, 1, 1 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 1, Trigger::Talk, 1003241, { prompt( 2 ), dialogue( 98 ) } )
      .count( Counter::BH, 1, 2 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( SeqFinish, Trigger::Talk, 1003239, { prompt( 2 ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( SubSea101 );
