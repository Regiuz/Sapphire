#include "quest/QuestRoute.h"

using namespace Sapphire;

// Give It to Me Raw
class SubWil095 : public ScriptAPI::QuestRoute
{
public:
  SubWil095() : QuestRoute( 66039 )
  {
    step( 0, Trigger::Talk, 1002061, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 2001368 )
      .interact( 6 )
      .count( Counter::AH, 3, 1 )
      .ambush( 1, { 3952090 } )
      .give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2001369 )
      .interact( 6 )
      .count( Counter::AH, 3, 2 )
      .ambush( 2, { 3952281 } )
      .give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2001735 )
      .interact( 6 )
      .count( Counter::AH, 3, 3 )
      .ambush( 3, { 3952286 } )
      .give( Counter::BH, 3 );
    step( SeqFinish, Trigger::Talk, 1002061, { prompt( 10 ), rewards( 11 ) } );
  }
};

EXPOSE_SCRIPT( SubWil095 );
