#include "quest/QuestRoute.h"

using namespace Sapphire;

// Show Me the Candy
class FesHlw022 : public ScriptAPI::QuestRoute
{
public:
  FesHlw022() : QuestRoute( 66708 )
  {
    step( 0, Trigger::Talk, 1005487, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1005487, { dialogue( 3 ) } );
    step( 2, Trigger::Talk, 1005489, { dialogue( 4 ) } ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 2002783, { dialogue( 6 ) } )
      .interact( 48 )
      .count( Counter::AL, 4, 1 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 3, Trigger::Talk, 2002784, { dialogue( 6 ) } )
      .interact( 48 )
      .count( Counter::AL, 4, 2 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 3, Trigger::Talk, 2002785, { dialogue( 6 ) } )
      .interact( 48 )
      .count( Counter::AL, 4, 3 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 3, Trigger::Talk, 2002786, { dialogue( 6 ) } )
      .interact( 48 )
      .count( Counter::AL, 4, 4 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 4, Trigger::Talk, 1005489, { prompt( 16 ), dialogue( 17 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 5, Trigger::Talk, 1005474, { dialogue( 20 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 6, Trigger::Talk, 1005479, { dialogue( 23 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 7, Trigger::Emote, 1005482, { dialogue( 25 ) } )
      .when( 7 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 )
      .give( Counter::CH, 1 );
    step( 8, Trigger::Emote, 1005482, { dialogue( 27 ) } )
      .when( 28 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 )
      .give( Counter::CH, 1 );
    step( 9, Trigger::Talk, 1005490, { dialogue( 30 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 10, Trigger::Talk, 1005490, { prompt( 35 ), dialogue( 36 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1005490, { prompt( 41 ), rewards( 42 ) } );
  }
};

EXPOSE_SCRIPT( FesHlw022 );
