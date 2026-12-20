#include "quest/QuestRoute.h"

using namespace Sapphire;

// Forest Friend
class GaiUsa104 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa104() : QuestRoute( 66254 )
  {
    step( 0, Trigger::Talk, 1006675, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1000584, { dialogue( 1 ) } );

    // Each listener identifies both a species and its local variant. Any of
    // the three objectives can finish last and must carry the five sprigs.
    step( 2, Trigger::Kill, 179 ).when( 223 ).count( Counter::BH, 5 ).give( Counter::BH, 5 );
    step( 2, Trigger::Kill, 7 ).when( 2157 ).count( Counter::BL, 5 ).give( Counter::BH, 5 );
    for( uint8_t i = 0; i < 5; ++i )
      step( 2, Trigger::Talk, 2001913 + i, { dialogue( 2 + i ) } )
        .interact( 1 ).count( Counter::AL, 5, i + 1 ).collect( Counter::CH ).give( Counter::BH, 5 );
    step( SeqFinish, Trigger::Talk, 1000580, { prompt( 12 ), rewards( 13 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa104 );
