#include "quest/QuestRoute.h"

using namespace Sapphire;

// Threads Unraveled
class GaiUsa109 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa109() : QuestRoute( 66259 )
  {
    step( 0, Trigger::Talk, 1000563, { prompt( 0 ), dialogue( 1 ) } );
    for( uint8_t i = 0; i < 3; ++i )
      step( 1, Trigger::Talk, 2001922 + i, { dialogue( 3 + 2 * i ) } )
        .interact( 1 ).count( Counter::AH, 3, i + 1 ).collect( Counter::CH ).give( Counter::BH, 3 );
    step( SeqFinish, Trigger::Talk, 1000563, { prompt( 8 ), rewards( 9 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa109 );
