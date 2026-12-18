#include "quest/QuestRoute.h"

using namespace Sapphire;

// Compulsory Catering
class SubWil087 : public ScriptAPI::QuestRoute
{
public:
  SubWil087() : QuestRoute( 65871 )
  {
    step( 0, Trigger::Talk, 1002071, { prompt( 0 ) } );
    step( 1, Trigger::Kill, 12 )
      .count( Counter::AL, 2 )
      .give( Counter::BH, 2 )
      .give( Counter::BL, 2 )
      .give( Counter::CH, 2 );
    step( 1, Trigger::Kill, 382 )
      .count( Counter::BH, 2 )
      .give( Counter::BH, 2 )
      .give( Counter::BL, 2 )
      .give( Counter::CH, 2 );
    step( 1, Trigger::Kill, 389 )
      .count( Counter::BL, 2 )
      .give( Counter::BH, 2 )
      .give( Counter::BL, 2 )
      .give( Counter::CH, 2 );
    step( SeqFinish, Trigger::Talk, 1002071, { prompt( 1 ), rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( SubWil087 );
