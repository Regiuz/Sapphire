#include "quest/QuestRoute.h"

using namespace Sapphire;

// Show Me the Candy
class FesHlw012 : public ScriptAPI::QuestRoute
{
public:
  FesHlw012() : QuestRoute( 66704 )
  {
    step( 0, Trigger::Talk, 1005472, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1005472, { dialogue( 3 ) } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1005474, { dialogue( 4 ) } ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1005489, { dialogue( 6 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 4, Trigger::Talk, 2002779, { dialogue( 9 ) } )
      .interact( 48 )
      .count( Counter::AL, 4, 1 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 )
      .give( Counter::CH, 1 );
    step( 4, Trigger::Talk, 2002780, { dialogue( 9 ) } )
      .interact( 48 )
      .count( Counter::AL, 4, 2 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 )
      .give( Counter::CH, 1 );
    step( 4, Trigger::Talk, 2002781, { dialogue( 9 ) } )
      .interact( 48 )
      .count( Counter::AL, 4, 3 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 )
      .give( Counter::CH, 1 );
    step( 4, Trigger::Talk, 2002782, { dialogue( 9 ) } )
      .interact( 48 )
      .count( Counter::AL, 4, 4 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 )
      .give( Counter::CH, 1 );
    step( 5, Trigger::Talk, 1005489, { prompt( 19 ), dialogue( 20 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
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
    step( 9, Trigger::Talk, 1005475, { dialogue( 30 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 10, Trigger::Talk, 1005475, { prompt( 35 ), dialogue( 36 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1005475, { prompt( 41 ), rewards( 42 ) } );
  }
};

EXPOSE_SCRIPT( FesHlw012 );
