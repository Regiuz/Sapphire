#include "quest/QuestRoute.h"

using namespace Sapphire;

// Buried Truth
class GaiUsa304 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa304() : QuestRoute( 66272 )
  {
    step( 0, Trigger::Talk, 1006195, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2002827 )
      .interact( 1 )
      .count( Counter::AL, 1, 1 )
      .collect( Counter::CH, 1 )
      .give( Counter::BH, 2 )
      .give( Counter::BL, 1 );
    step( 1, Trigger::Talk, 2002828 )
      .interact( 1 )
      .count( Counter::AL, 1, 2 )
      .collect( Counter::CH, 1 )
      .give( Counter::BH, 2 )
      .give( Counter::BL, 1 );
    step( 1, Trigger::Talk, 2001947 )
      .interact( 1 )
      .count( Counter::BH, 2, 3 )
      .collect( Counter::BL, 1 )
      .give( Counter::BH, 2 )
      .give( Counter::BL, 1 );
    step( 1, Trigger::Talk, 2001948 )
      .interact( 1 )
      .count( Counter::BH, 2, 4 )
      .collect( Counter::BL, 1 )
      .give( Counter::BH, 2 )
      .give( Counter::BL, 1 );
    step( 1, Trigger::Talk, 2002829 )
      .interact( 1 )
      .count( Counter::BH, 2, 5 )
      .collect( Counter::BL, 1 )
      .give( Counter::BH, 2 )
      .give( Counter::BL, 1 );
    step( 1, Trigger::Talk, 2002830 )
      .interact( 1 )
      .count( Counter::BH, 2, 6 )
      .collect( Counter::BL, 1 )
      .give( Counter::BH, 2 )
      .give( Counter::BL, 1 );
    step( SeqFinish, Trigger::Talk, 1006195, { prompt( 14 ), rewards( 15 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa304 );
