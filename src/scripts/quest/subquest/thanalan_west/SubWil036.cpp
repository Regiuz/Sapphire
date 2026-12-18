#include "quest/QuestRoute.h"

using namespace Sapphire;

// Getting Your Bearings
class SubWil036 : public ScriptAPI::QuestRoute
{
public:
  SubWil036() : QuestRoute( 65764 )
  {
    step( 0, Trigger::Talk, 1002030, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2001276 )
      .interact( 1 )
      .count( Counter::AH, 3, 1 )
      .ambush( 1, { 3923955 } )
      .give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2001356 )
      .interact( 1 )
      .count( Counter::AH, 3, 2 )
      .ambush( 2, { 3949791 } )
      .give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2001357 )
      .interact( 1 )
      .count( Counter::AH, 3, 3 )
      .ambush( 3, { 3949797 } )
      .give( Counter::BH, 3 );
    step( SeqFinish, Trigger::Talk, 1002044, { prompt( 11 ), rewards( 12 ) } );
  }
};

EXPOSE_SCRIPT( SubWil036 );
