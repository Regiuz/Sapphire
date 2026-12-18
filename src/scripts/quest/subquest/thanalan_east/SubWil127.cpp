#include "quest/QuestRoute.h"

using namespace Sapphire;

// Green Thumb
class SubWil127 : public ScriptAPI::QuestRoute
{
public:
  SubWil127() : QuestRoute( 66173 )
  {
    step( 0, Trigger::Talk, 1003941, { prompt( 0 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 2001422 ).interact( 1 ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1003941, { prompt( 4 ), dialogue( 5 ) } ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 2001446 )
      .interact( 1 )
      .count( Counter::AL, 4, 1 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 3, Trigger::Talk, 2001447 )
      .interact( 1 )
      .count( Counter::AL, 4, 2 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 3, Trigger::Talk, 2001448 )
      .interact( 1 )
      .count( Counter::AL, 4, 3 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 3, Trigger::Talk, 2001449 )
      .interact( 1 )
      .count( Counter::AL, 4, 4 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 4, Trigger::Talk, 1003941, { dialogue( 19 ) } ).give( Counter::CH, 1 ).give( Counter::CL, 1 );
    step( 5, Trigger::UseItem, 2001450 )
      .count( Counter::AH, 3, 1 )
      .ambush( 1, { 4097176 } )
      .give( Counter::BH, 3 )
      .give( Counter::BL, 3 );
    step( 5, Trigger::UseItem, 2001451 )
      .count( Counter::AH, 3, 2 )
      .ambush( 2, { 4097181 } )
      .give( Counter::BH, 3 )
      .give( Counter::BL, 3 );
    step( 5, Trigger::UseItem, 2001452 )
      .count( Counter::AH, 3, 3 )
      .ambush( 3, { 3986940 } )
      .give( Counter::BH, 3 )
      .give( Counter::BL, 3 );
    step( SeqFinish, Trigger::Talk, 1003941, { rewards( 26 ) } );
  }
};

EXPOSE_SCRIPT( SubWil127 );
