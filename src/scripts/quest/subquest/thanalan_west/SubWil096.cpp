#include "quest/QuestRoute.h"

using namespace Sapphire;

// No Tool Gets Left Behind
class SubWil096 : public ScriptAPI::QuestRoute
{
public:
  SubWil096() : QuestRoute( 66040 )
  {
    step( 0, Trigger::Talk, 1002062, { prompt( 0 ) } )
      .give( Counter::CH, 1 )
      .give( Counter::CL, 1 )
      .give( Counter::DH, 1 );
    step( 1, Trigger::Talk, 2001371 )
      .interact( 6 )
      .count( Counter::AL, 1, 1 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 )
      .give( Counter::CH, 1 );
    step( 1, Trigger::Talk, 2001372 )
      .interact( 6 )
      .count( Counter::BH, 1, 2 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 )
      .give( Counter::CH, 1 );
    step( 1, Trigger::Talk, 2001373 )
      .interact( 6 )
      .count( Counter::BL, 1, 3 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 )
      .give( Counter::CH, 1 );
    step( SeqFinish, Trigger::Talk, 1002062, { prompt( 10 ), rewards( 11 ) } );
  }
};

EXPOSE_SCRIPT( SubWil096 );
